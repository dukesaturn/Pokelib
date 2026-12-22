# 4. Entrenadores, PC, Pokédex, intercambios y huevos

[Italiano](../../it/guide/04-trainers.md) · [English](../../en/guide/04-trainers.md) · [Français](../../fr/guide/04-trainers.md) · [Índice](../00-index.md)

Hay dos tipos de entrenador: el `Player` (quien juega) y el `Npc` (los demás). Ambos tienen **equipo, mochila y dinero**.

```cpp
pokelib::Player jugador = game->trainerFactory().createPlayer("player", "Rojo");
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");   // de data/trainers/
```

El jugador tiene dos identificadores. `id()` es la clave de texto que eliges tú (aquí `"player"`): sirve para los Pokémon (`ownerId`) y para el guardado. `trainerNumber()` es el **ID de entrenador**: 16 cifras decimales aleatorias, generadas cuando se crea el `Player` y escritas en el archivo de guardado (`trainerNumber`), así que no cambian en cada carga. Un guardado antiguo sin el campo recibe uno nuevo; un valor que no sea de 16 cifras hace que se lance `SaveError`. Los `Npc` no lo tienen; los Pokémon recuerdan nombre y número de su primer entrenador.

Normalmente el jugador no lo creas así: usas `game->newGame(...)`, que le da también la [dotación inicial](12-game-loop.md#la-partida-nueva).

## En breve

| Quiero... | Uso |
|---|---|
| dar un Pokémon | `gifts().give(player, pokemon)` |
| el inicial | `gifts().chooseStarter(player, pokemon)` |
| un entrenador de los datos | `trainerFactory().createNpc("rival_blue")` |
| intercambiar | `pokemonTrade().trade(a, 0, b, 0)` |
| usar la guardería | `breeding().deposit(player, 0)` |

- **Eventos que se lanzan:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Puedes cambiar:** qué ocurre después, con los [eventos](02-events.md); huevos en `game.json`
- **Todos los detalles:** [servicios](../reference/02-pokemon-trainers.md), [modelos](../reference/06-models.md)

## El equipo

```cpp
player.party();                   // hasta 6 Pokémon
player.swapParty(0, 1);           // cambia el orden
player.partyMember(0).heal(10);   // modifica un Pokémon
player.ableCount();               // cuántos pueden combatir
player.healAll();                 // cura a todos
```

## Dar un Pokémon al jugador

Inicial, captura, regalo: la llamada es siempre una.

```cpp
const auto destino = player.receivePokemon(game->pokemonFactory().create("pidgey", 4));
if (destino == pokelib::ReceiveDestination::Pc) {
    /* "se ha enviado al PC" */
}
if (destino == pokelib::ReceiveDestination::None) {
    /* no hay sitio */
}
```

Llena el equipo, después el PC, y marca la especie en la Pokédex.

Si es un momento del juego (un regalo, el inicial) pasa por `gifts()`: hace lo mismo y ejecuta el evento, así puedes reaccionar.

```cpp
game->gifts().give(player, game->pokemonFactory().create("eevee", 10));
// establece has_starter
game->gifts().chooseStarter(player, game->pokemonFactory().create("squirtle", 5));
```

## El PC

```cpp
player.depositToPc(1);               // false si fuera el último capaz de luchar
player.withdrawFromPc(0, 0);         // caja 0, casilla 0
if (auto p = player.pc().at(0, 0)) {
    /* p->get() es el Pokémon de esa casilla */
}
```

En el PC hay también objetos (`player.pcItems()`). El número y el tamaño de las cajas están en los datos. Si el PC debe funcionar solo en los Centros, usa el [servicio del Centro](11-places-and-people.md#centro-pokémon-y-pc).

## La Pokédex

Cada especie es no vista, vista o capturada. Los combates la actualizan solos.

```cpp
player.pokedex().markSeen("mew");   // por ejemplo después de una secuencia
player.pokedex().caughtCount();
for (const auto& entrada : player.pokedex().entries()) {
    /* dexNumber, speciesId, status */
}
```

La ficha de una especie (altura, peso, habilidades, sexo, grupos huevo, captura y descripción) se lee de los datos, sin servicios adicionales:

```cpp
const auto& especie = context.data().species("bulbasaur");
especie.heightDm;      // decímetros: 7 = 0,7 m
especie.weightHg;      // hectogramos: 69 = 6,9 kg
especie.abilities;     // ids; el nombre es ability.<id>
especie.malePercent;   // vacío = sin sexo
especie.eggGroups;     // ids; el nombre es egg_group.<id>
especie.catchRate;
context.localization().text("species_description." + especie.id);
```

## Dinero, medallas y pasos

```cpp
player.addMoney(500);
if (player.spendMoney(200)) {
    /* pagado */
}
player.addBadge("boulder");
player.hasBadge("boulder");
```

## Los entrenadores NPC

Están escritos en los datos. Un `Npc` te dice también cómo presentarlo:

```cpp
auto& texto = game->localization();
texto.text(rival.nameKey());   // el nombre
rival.trainerClass();          // la clase, para elegir el sprite
if (auto linea = rival.dialogueKey("intro"))
    texto.text(*linea);
```

Para ponerlos en el mapa y que te desafíen, mira el [capítulo 11](11-places-and-people.md#entrenadores-en-el-mapa).

## Intercambios

El intercambio se produce entre dos jugadores (dos partidas, o un PNJ que hayas construido como `Player`).

```cpp
pokelib::Player amigo = game->trainerFactory().createPlayer("amigo", "Verde");
amigo.receivePokemon(game->pokemonFactory().create("kadabra", 20));

auto& intercambios = game->pokemonTrade();
if (intercambios.canTrade(player, 0, amigo, 0)) {
    const auto resultado = intercambios.trade(player, 0, amigo, 0);
    if (resultado.firstEvolvedInto) {
        /* el Pokémon recibido por player ha evolucionado */
    }
}
```

El Pokémon recuerda a su primer entrenador: `originalTrainerId()` (la clave de texto), `originalTrainerName()` (el nombre) y `originalTrainerNumber()` (el ID de entrenador de 16 cifras, vacío para los `Npc`), y las evoluciones por intercambio se producen aquí. Llevar los datos de una máquina a otra (red, archivo) es cosa tuya.

## Guardería y huevos

Decides tú dónde está la guardería; la biblioteca gestiona lo que ocurre dentro.

```cpp
auto& guarderia = game->breeding();
guarderia.deposit(player, 0);   // deja el primer Pokémon (máximo dos)
guarderia.deposit(player, 0);
guarderia.step(player, 1);   // hace avanzar la guardería un paso
if (guarderia.hasEgg(player))
    guarderia.collectEgg(player);

for (std::size_t i : guarderia.stepEggs(player, 1)) {
    /* el huevo del puesto i ha eclosionado */
}
guarderia.withdraw(player, 0);
```

- Dos Pokémon hacen huevos si son macho y hembra y tienen un grupo huevo en común (`compatible`).
- La cría es la primera evolución de la madre y hereda algunos IV.
- Un huevo (`isEgg()`) no combate y no se cura.
- Probabilidades y pasos necesarios se ajustan en `config/game.json`.

Si mueves al jugador con [`exploration().step`](12-game-loop.md), guardería y huevos ya avanzan solos (evento `step_taken`): **no** llames a `step` y `stepEggs`, contarías cada paso dos veces.

Ejemplos: `trainer_factory_example`, `trade_example`, `breeding_example`.

Siguiente: [5. Objetos](05-items.md)
