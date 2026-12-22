# 2. Pokémon y entrenadores

[← Referencia](00-index.md)

Capítulos de la guía: [Pokémon](../guide/03-pokemon.md), [Entrenadores](../guide/04-trainers.md), [Objetos](../guide/05-items.md).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [PokemonFactory: `pokemon_factory`](#pokemonfactory-pokemon_factory) | Crea y reconstruye Pokémon |
| [TrainerFactory: `trainer_factory`](#trainerfactory-trainer_factory) | Crea jugadores y entrenadores |
| [EvolutionService: `evolutions`](#evolutionservice-evolutions) | Hace evolucionar |
| [FriendshipService: `friendship`](#friendshipservice-friendship) | Cambia la amistad |
| [GiftService: `gifts`](#giftservice-gifts) | Da un Pokémon al jugador |
| [ItemService: `item_service`](#itemservice-item_service) | Usa los objetos |
| [PokedexService: `pokedex`](#pokedexservice-pokedex) | Registra especies vistas y capturadas |
| [ObedienceService: `obedience`](#obedienceservice-obedience) | El nivel hasta el que te obedecen |
| [BreedingService: `breeding`](#breedingservice-breeding) | Guardería y huevos |
| [PokemonTradeService: `pokemon_trade`](#pokemontradeservice-pokemon_trade) | Intercambios entre entrenadores |

## PokemonFactory: `pokemon_factory`

### Métodos

| Método | Hace |
|---|---|
| `create(especie, nivel)` | un Pokémon con naturaleza, IV, sexo y habilidad al azar |
| `create(PokemonSpec)` | un Pokémon con lo que decidas tú |
| `restore(PokemonState)` | reconstruye un Pokémon a partir de `snapshot()` |

Si no indicas los movimientos, recibe los últimos aprendidos a su nivel.

### Ejemplo

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### Qué puedes hacer

Iniciales, legendarios con IV fijos, variocolor de un evento, huevos de regalo, copias de un Pokémon.

### Sustituir

No. Reglas como los IV máximos y la probabilidad de variocolor están en `config/game.json`. Para forzar algo usa `PokemonSpec`.

### Usado por la biblioteca en

Entrenadores, encuentros salvajes, guardería, guardados. Un envoltorio no cambia los Pokémon creados allí.

## TrainerFactory: `trainer_factory`

### Métodos

| Método | Hace |
|---|---|
| `create_player(id, nombre)` | un jugador vacío, sin evento `new_game` |
| `create_npc(idEntrenador)` | el entrenador de los JSON, con equipo y mochila |

### Ejemplo

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

Para empezar una partida usa `game.new_game`.

### Qué puedes hacer

Un segundo jugador para intercambios y combates locales, la vista previa del equipo de un líder de gimnasio.

### Sustituir

No. Los equipos están en `trainers/*.json`. Para cambiar el inicio de la partida cambia `config/newgame.json` o sustituye el evento `new_game`.

### Usado por la biblioteca en

`new_game`, entrenadores en el mapa, sesiones de combate, guardados.

## EvolutionService: `evolutions`

### Métodos

| Método | Hace |
|---|---|
| `pending(player, índice)` | la especie en la que puede evolucionar por nivel, si la hay |
| `evolve(player, índice)` | lo hace evolucionar |
| `evolve_to(player, índice, especie)` | evolución que decides tú |

Ejecuta el evento `evolution`.

### Ejemplo

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

Atención: los eventos `victory`, `wild_victory`, `caught` y `fled` hacen evolucionar por su cuenta a quien está listo. Para pedir confirmación debes sustituirlos.

### Qué puedes hacer

Pedir confirmación antes de evolucionar, evoluciones especiales en un lugar.

### Sustituir

Las condiciones están en los JSON de las especies.

### Usado por la biblioteca en

Los eventos de fin de combate.

## FriendshipService: `friendship`

`change(player, índice, delta)` cambia la amistad y devuelve el valor nuevo. Ejecuta `friendship_changed` (un evento vacío: para rellenar u observar).

### Ejemplo

```python
game.friendship.change(player, 0, 10)
```

### Qué puedes hacer

Masajes, bayas, penalizaciones.

### Sustituir

Los aumentos automáticos están en los eventos `level_up` y `pokemon_fainted`: sustituye esos.

### Usado por la biblioteca en

`level_up`, `pokemon_fainted`.

## GiftService: `gifts`

### Métodos

| Método | Hace | Eventos |
|---|---|---|
| `give(player, pokemon)` | al equipo, o al PC si está lleno | `pokemon_received` |
| `choose_starter(player, pokemon)` | igual que el anterior | también `starter_chosen` |

Devuelve `Party`, `Pc` o `None` (sin sitio).

### Ejemplo

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "No hay sitio\n"
```

### Sustituir

Dónde acaba el Pokémon no. Qué ocurre después sí: `pokemon_received` lo marca en la Pokédex, `starter_chosen` establece el flag `has_starter`.

### Usado por la biblioteca en

Ninguno. Basta un envoltorio.

## ItemService: `item_service`

### Métodos

| Método | Hace |
|---|---|
| `can_use(item, pokemon)` | dice si tendría efecto |
| `use(item, pokemon)` | aplica, sin tocar la mochila |
| `use_from_bag(bag, id, pokemon)` | aplica y consume |
| `use_on_party(player, id, índice)` | igual que el anterior, y ejecuta los eventos |

`ItemUseContext` lleva `move_slot` (para los éteres) y `replace_move_slot` (para las MT con cuatro movimientos). `ItemUseResult` dice si se ha usado, con los mensajes ya traducidos. Las MO no se consumen.

### Ejemplo

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

En el juego usa `use_on_party`: es el único que ejecuta `item_used`, `level_up` y `evolution`.

### Qué puedes hacer

Menú de mochila, apagar las opciones inútiles, MT, piedras evolutivas.

### Sustituir

El servicio no. Un objeto nuevo se hace en JSON combinando los efectos existentes. Un efecto realmente nuevo requiere C++ en la biblioteca.

### Usado por la biblioteca en

Motor de combate y menú de combate.

## PokedexService: `pokedex`

Registra las especies vistas y capturadas. El modelo `Pokedex` solo sabe contar; el servicio sabe cómo se registra una especie: la registra junto con su forma base.

### Métodos

| Método | Hace |
|---|---|
| `register_seen(player, especie)` | marca una especie como vista |
| `register_caught(player, especie)` | marca una especie como capturada (y vista) |
| `seen_count(player)`, `caught_count(player)` | cuántas especies base |

### Ejemplo

```python
print(f"{game.pokedex.caught_count(player)} capturados\n")
```

### Qué puedes hacer

Pantalla de la Pokédex, premios por hitos (por ejemplo en un observador de `caught`).

### Sustituir

Los eventos que lo llaman.

### Usado por la biblioteca en

Los eventos `evolution`, `pokemon_received`, `trade_completed` y `egg_hatched` (`register_caught`).

## ObedienceService: `obedience`

Guarda el **nivel hasta el que los Pokémon te obedecen**. Parte de 10 (`baseObedienceLevel` en `game.json`) y sube con las medallas.

### Métodos

| Método | Hace |
|---|---|
| `level(player)` | el nivel actual |
| `raise(player, nivel)` | lo sube (nunca lo baja) hasta `maxLevel` |
| `obeys(player, pokemon)` | `true` si el Pokémon obedece: lo has entrenado tú (eres su entrenador original) o su nivel no supera el de obediencia |

El nivel viene de `badge_earned`: quien da la medalla tiene `"obedienceLevel"` en su JSON (de 1 a `maxLevel`; `VictoryEvent` lo pasa como `amount`, la Liga pasa el máximo). **El motor de combate todavía no aplica la desobediencia**: `obeys` te sirve para hacerlo en tu controller.

### Ejemplo

```python
if not game.obedience.obeys(player, pokemon):
    mostrar_desobediencia(pokemon)
```

## BreedingService: `breeding`

### Métodos

| Método | Hace |
|---|---|
| `compatible(a, b)`, `egg_chance_percent(a, b)` | para decir al jugador si la pareja sirve |
| `deposit(player, índice)`, `withdraw(player, puesto)` | la guardería |
| `step(player, pasos)` | hace avanzar la guardería |
| `has_egg(player)`, `collect_egg(player)` | el huevo listo |
| `step_eggs(player, pasos)` | hace avanzar los huevos del equipo, devuelve los que han eclosionado |
| `make_egg(player, a, b)` | un huevo al instante |

Ejecuta `egg_hatched`, que marca la especie en la Pokédex y lleva la amistad a al menos 120. Los pasos ya avanzan solos con `exploration.step`.

### Ejemplo

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### Sustituir

Probabilidades y pasos están en `config/game.json`. Para cambiar qué ocurre en cada paso sustituye `step_taken`.

### Usado por la biblioteca en

`step_taken`.

## PokemonTradeService: `pokemon_trade`

`can_trade(a, i, b, j)` y `trade(a, i, b, j)`. Hace evolucionar a quien evoluciona por intercambio. Ejecuta `trade_completed` para ambos.

### Ejemplo

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### Qué puedes hacer

Intercambios con un NPC o entre dos guardados.

### Sustituir

No.

### Usado por la biblioteca en

Ninguno. Basta un envoltorio.
