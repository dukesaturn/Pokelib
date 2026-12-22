# 2. Pokémon y entrenadores

[← Referencia](00-index.md)

Capítulos de la guía: [Pokémon](../guide/03-pokemon.md), [Entrenadores](../guide/04-trainers.md), [Objetos](../guide/05-items.md).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [IPokemonFactory: `pokemonFactory()`](#ipokemonfactory-pokemonfactory) | Crea y reconstruye Pokémon |
| [ITrainerFactory: `trainerFactory()`](#itrainerfactory-trainerfactory) | Crea jugadores y entrenadores |
| [IEvolutionService: `evolutions()`](#ievolutionservice-evolutions) | Hace evolucionar |
| [IFriendshipService: `friendship()`](#ifriendshipservice-friendship) | Cambia la amistad |
| [IGiftService: `gifts()`](#igiftservice-gifts) | Da un Pokémon al jugador |
| [IItemService: `itemService()`](#iitemservice-itemservice) | Usa los objetos |
| [IPokedexService: `pokedex()`](#ipokedexservice-pokedex) | Registra especies vistas y capturadas |
| [IObedienceService: `obedience()`](#iobedienceservice-obedience) | El nivel hasta el que te obedecen |
| [IBreedingService: `breeding()`](#ibreedingservice-breeding) | Guardería y huevos |
| [IPokemonTradeService: `pokemonTrade()`](#ipokemontradeservice-pokemontrade) | Intercambios entre entrenadores |

## IPokemonFactory: `pokemonFactory()`

### Métodos

| Método | Hace |
|---|---|
| `create(especie, nivel)` | un Pokémon con naturaleza, IV, sexo y habilidad al azar |
| `create(PokemonSpec)` | un Pokémon con lo que decides tú |
| `restore(PokemonState)` | reconstruye un Pokémon a partir de `snapshot()` |

Si no indicas los movimientos, recibe los últimos aprendidos a su nivel.

### Declaración

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### Ejemplo

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### Qué puedes hacer

Iniciales, legendarios con IV fijos, variocolores de un evento, huevos de regalo, copias de un Pokémon.

### Sustituir

No. Reglas como los IV máximos y la probabilidad de variocolor están en `config/game.json`. Para forzar algo usa `PokemonSpec`.

### Usado por la biblioteca en

Entrenadores, encuentros salvajes, guardería, guardados. Un envoltorio no cambia los Pokémon creados allí.

## ITrainerFactory: `trainerFactory()`

### Métodos

| Método | Hace |
|---|---|
| `createPlayer(id, nombre)` | un jugador vacío, sin evento `new_game` |
| `createNpc(idEntrenador)` | el entrenador de los JSON, con equipo y mochila |

### Declaración

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### Ejemplo

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

Para empezar una partida usa `game.newGame`.

### Qué puedes hacer

Un segundo jugador para intercambios y combates locales, la vista previa del equipo de un líder de gimnasio.

### Sustituir

No. Los equipos están en `trainers/*.json`. Para cambiar el inicio de la partida cambia `config/newgame.json` o sustituye el evento `new_game`.

### Usado por la biblioteca en

`newGame`, entrenadores en el mapa, sesiones de combate, guardados.

## IEvolutionService: `evolutions()`

### Métodos

| Método | Hace |
|---|---|
| `pending(player, índice)` | la especie en la que puede evolucionar por nivel, si la hay |
| `evolve(player, índice)` | la hace evolucionar |
| `evolveTo(player, índice, especie)` | evolución que decides tú |

Ejecuta el evento `evolution`.

### Declaración

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### Ejemplo

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

Atención: los eventos `victory`, `wild_victory`, `caught` y `fled` hacen evolucionar por su cuenta a quien está listo. Para pedir confirmación tienes que sustituirlos.

### Qué puedes hacer

Pedir confirmación antes de evolucionar, evoluciones especiales en un lugar.

### Sustituir

Las condiciones están en los JSON de las especies.

### Usado por la biblioteca en

Los eventos de fin de combate.

## IFriendshipService: `friendship()`

`change(player, índice, delta)` cambia la amistad y devuelve el valor nuevo. Ejecuta `friendship_changed` (un evento vacío: para rellenar u observar).

### Declaración

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### Ejemplo

```cpp
game.friendship().change(player, 0, 10);
```

### Qué puedes hacer

Masajes, bayas, penalizaciones.

### Sustituir

Los aumentos automáticos están en los eventos `level_up` y `pokemon_fainted`: sustituye esos.

### Usado por la biblioteca en

`level_up`, `pokemon_fainted`.

## IGiftService: `gifts()`

### Métodos

| Método | Hace | Eventos |
|---|---|---|
| `give(player, pokemon)` | al equipo, o al PC si está lleno | `pokemon_received` |
| `chooseStarter(player, pokemon)` | igual que el anterior | también `starter_chosen` |

Devuelve `Party`, `Pc` o `None` (sin sitio).

### Declaración

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### Ejemplo

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "No hay sitio\n";
```

### Sustituir

Dónde acaba el Pokémon no. Qué ocurre después sí: `pokemon_received` lo marca en la Pokédex, `starter_chosen` establece el flag `has_starter`.

### Usado por la biblioteca en

Nadie. Un envoltorio basta.

## IItemService: `itemService()`

### Métodos

| Método | Hace |
|---|---|
| `canUse(item, pokemon)` | dice si tendría efecto |
| `use(item, pokemon)` | aplica, sin tocar la mochila |
| `useFromBag(bag, id, pokemon)` | aplica y consume |
| `useOnParty(player, id, índice)` | igual que el anterior, y ejecuta los eventos |

`ItemUseContext` lleva `moveSlot` (para los éteres) y `replaceMoveSlot` (para las MT con cuatro movimientos). `ItemUseResult` dice si se ha usado, con los mensajes ya traducidos. Las MO no se consumen.

### Declaración

```cpp
class IItemService {
public:
    bool canUse(const ItemData& item, const Pokemon& target,
                const ItemUseContext& context = {}) const;
    ItemUseResult use(const ItemData& item, Pokemon& target,
                      const ItemUseContext& context = {}) const;
    ItemUseResult useFromBag(Bag& bag, std::string_view itemId, Pokemon& target,
                             const ItemUseContext& context = {}) const;
    ItemUseResult useOnParty(Player& player, std::string_view itemId, std::size_t partyIndex,
                             const ItemUseContext& context = {}) const;
};
```

### Ejemplo

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

En el juego usa `useOnParty`: es el único que ejecuta `item_used`, `level_up` y `evolution`.

### Qué puedes hacer

Menú de la mochila, apagar las opciones inútiles, MT, piedras evolutivas.

### Sustituir

El servicio no. Un objeto nuevo se hace en JSON combinando los efectos existentes. Un efecto de verdad nuevo requiere C++ en la biblioteca.

### Usado por la biblioteca en

Motor de combate y menú de combate.

## IPokedexService: `pokedex()`

Registra las especies vistas y capturadas. El modelo `Pokedex` solo sabe contar; el servicio sabe cómo se registra una especie: la registra junto con su forma base.

### Métodos

| Método | Hace |
|---|---|
| `registerSeen(player, especie)` | marca una especie como vista |
| `registerCaught(player, especie)` | marca una especie como capturada (y vista) |
| `seenCount(player)`, `caughtCount(player)` | cuántas especies base |

### Declaración

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### Ejemplo

```cpp
std::cout << game.pokedex().caughtCount(player) << " capturados\n";
```

### Qué puedes hacer

Pantalla de la Pokédex, premios por hitos (por ejemplo en un observador de `caught`).

### Sustituir

Los eventos que lo llaman.

### Usado por la biblioteca en

Los eventos `evolution`, `pokemon_received`, `trade_completed` y `egg_hatched` (`registerCaught`).

## IObedienceService: `obedience()`

Mantiene el **nivel hasta el que los Pokémon te obedecen**. Parte de 10 (`kBaseObedienceLevel`) y sube con las medallas.

### Métodos

| Método | Hace |
|---|---|
| `level(player)` | el nivel actual |
| `raise(player, nivel)` | lo sube (nunca lo baja) hasta `maxLevel` |
| `obeys(player, pokemon)` | `true` si el Pokémon obedece: lo has entrenado tú (eres su entrenador original) o su nivel no supera el de obediencia |

El nivel viene de `badge_earned`: quien da la medalla tiene `"obedienceLevel"` en su JSON (de 1 a `maxLevel`; `VictoryEvent` lo pasa como `amount`, la Liga pasa el máximo). **El motor de combate todavía no aplica la desobediencia**: `obeys` te sirve para hacerlo en tu controller.

### Declaración

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### Ejemplo

```cpp
if (!game.obedience().obeys(player, pokemon))
    mostrarDesobediencia(pokemon);
```

## IBreedingService: `breeding()`

### Métodos

| Método | Hace |
|---|---|
| `compatible(a, b)`, `eggChancePercent(a, b)` | para decir al jugador si la pareja sirve |
| `deposit(player, índice)`, `withdraw(player, puesto)` | la guardería |
| `step(player, pasos)` | hace avanzar la guardería |
| `hasEgg(player)`, `collectEgg(player)` | el huevo listo |
| `stepEggs(player, pasos)` | hace avanzar los huevos del equipo, devuelve los que han eclosionado |
| `makeEgg(player, a, b)` | un huevo al instante |

Ejecuta `egg_hatched`, que marca la especie en la Pokédex y lleva la amistad a al menos 120. Los pasos ya avanzan solos con `exploration().step`.

### Declaración

```cpp
class IBreedingService {
public:
    bool compatible(const Pokemon& first, const Pokemon& second) const;
    int eggChancePercent(const Pokemon& first, const Pokemon& second) const;
    Pokemon makeEgg(const Player& player, const Pokemon& first, const Pokemon& second) const;

    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t slot) const;
    void step(Player& player, int steps) const;
    bool hasEgg(const Player& player) const;
    bool collectEgg(Player& player) const;

    std::vector<std::size_t> stepEggs(Player& player, int steps) const;
};
```

### Ejemplo

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### Sustituir

Probabilidades y pasos están en `config/game.json`. Para cambiar lo que ocurre en cada paso sustituye `step_taken`.

### Usado por la biblioteca en

`step_taken`.

## IPokemonTradeService: `pokemonTrade()`

`canTrade(a, i, b, j)` y `trade(a, i, b, j)`. Hace evolucionar a quien evoluciona por intercambio. Ejecuta `trade_completed` para ambos.

### Declaración

```cpp
struct PokemonTradeResult {
    std::optional<std::string> firstEvolvedInto;
    std::optional<std::string> secondEvolvedInto;
};

class IPokemonTradeService {
public:
    bool canTrade(const Player& first, std::size_t firstIndex, const Player& second,
                  std::size_t secondIndex) const;
    PokemonTradeResult trade(Player& first, std::size_t firstIndex, Player& second,
                             std::size_t secondIndex) const;
};
```

### Ejemplo

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### Qué puedes hacer

Intercambios con un NPC o entre dos guardados.

### Sustituir

No.

### Usado por la biblioteca en

Nadie. Un envoltorio basta.
