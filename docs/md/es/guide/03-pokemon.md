# 3. Pokémon

[Italiano](../../it/guide/03-pokemon.md) · [English](../../en/guide/03-pokemon.md) · [Français](../../fr/guide/03-pokemon.md) · [Índice](../00-index.md)

Un `Pokemon` es un objeto completo: tiene estadísticas, movimientos, experiencia, un estado de salud. Lo crea la fábrica, y después hablas con él directamente.

## En breve

| Quiero... | Uso |
|---|---|
| crear un Pokémon | `pokemonFactory().create("pikachu", 12)` |
| decidir sus detalles | `pokemonFactory().create(spec)` |
| hacerlo evolucionar | `evolutions().evolve(player, 0)` |
| subir la amistad | `friendship().change(player, 0, 5)` |
| curarlo | `pokemon.restoreFully()` |

- **Eventos que se lanzan:** `level_up`, `evolution`, `friendship_changed`
- **Puedes cambiar:** los efectos de niveles y evoluciones con los [eventos](02-events.md); los límites en `game.json`
- **Todos los detalles:** [servicios](../reference/02-pokemon-trainers.md), [modelo `Pokemon`](../reference/06-models.md)

## Crear uno

```cpp
auto& factory = game->pokemonFactory();
pokelib::Pokemon sencillo = factory.create("charmander", 5);
```

Si quieres decidir los detalles (un legendario, un regalo, el inicial del rival), rellena una `PokemonSpec`. Todo lo que no escribas se elige por ti.

```cpp
pokelib::PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 12;
spec.nickname = "Chispa";
spec.natureId = "jolly";
spec.gender = pokelib::Gender::Female;
spec.shiny = true;
spec.heldItemId = "oran_berry";
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
pokelib::Pokemon chispa = game->pokemonFactory().create(spec);
```

Puedes fijar también `ivs` y `abilityId`. Sin `moves`, conoce los últimos cuatro movimientos que la especie aprende hasta ese nivel.

## Leerlo (para las pantallas)

| Quieres mostrar | Llama a |
|---|---|
| nombre y especie | `nickname()`, `species().id` |
| nivel y experiencia | `level()`, `experience()`, `experienceForNextLevel()` |
| salud | `hp()`, `maxHp()`, `isFainted()`, `status()` |
| estadísticas | `stat(pokelib::Stat::Attack)`, `ivs()`, `evs()` |
| carácter | `nature()`, `gender()`, `abilityId()`, `shiny()` |
| movimientos | `moves()` (id, PP actuales y máximos) |
| el resto | `heldItemId()`, `friendship()`, `originalTrainerId()` |

Recuerda que son **ids**: el texto lo obtienes de la [localización](07-text-and-random.md).

## Salud y estado

```cpp
pokemon.takeDamage(10);   // devuelve el daño realmente infligido
pokemon.heal(20);
pokemon.setStatus(pokelib::Status::Poison);   // false si no puede recibirlo
pokemon.restoreFully();                       // PS, estado y PP
```

- Un Pokémon tiene un solo estado a la vez: quemadura, congelación, parálisis, envenenamiento, envenenamiento grave o sueño.
- Algunos tipos son inmunes (un tipo Fuego no se quema). La lista está en los datos.
- Con 0 PS está debilitado; `revive(ps)` lo reanima.

## Experiencia, niveles y movimientos nuevos

En combate la experiencia llega sola. Fuera, la das tú:

```cpp
pokelib::LevelUpResult subida = pokemon.gainExperience(5000);
for (const std::string& movimiento : subida.learnedMoves) {
    /* anuncia: ha aprendido... */
}
```

Si los cuatro huecos están llenos, el movimiento nuevo se queda **en espera**: pregunta al jugador qué hacer.

```cpp
while (!pokemon.pendingMoves().empty()) {
    const std::string movimiento = pokemon.pendingMoves().front();
    if (pokemon.canForgetMove(0))
        pokemon.learnPendingMove(movimiento, 0);   // en lugar del primero
    else
        pokemon.discardPendingMove(movimiento);   // o renuncia
}
```

Los movimientos MO no se pueden olvidar: para eso está `canForgetMove`.

**Recordador de movimientos:** `relearnableMoves()` enumera los movimientos que el Pokémon podría recuperar. Haz de ello un personaje de tu juego y luego usa `learnMove` (hueco libre) o `replaceMove(hueco, movimiento)`.

## Evolución

Para los Pokémon del equipo usa el servicio `evolutions()`: hace evolucionar, marca la especie en la Pokédex y ejecuta el evento `evolution`.

```cpp
auto& evoluciones = game->evolutions();
if (auto nueva = evoluciones.pending(player, 0)) {   // ¿puede evolucionar por nivel?
    // muestra la animación, deja cancelar
    evoluciones.evolve(player, 0);
}
evoluciones.evolveTo(player, 0, "raichu");   // la especie la decides tú
```

Para las piedras usa el [objeto](05-items.md). Con el Pokémon en la mano puedes preguntar también por los demás desencadenantes: `itemEvolution("fire_stone")` y `friendshipEvolution("night")`. La evolución por intercambio la aplica el [servicio de intercambios](04-trainers.md#intercambios).

**Atención:** después de un combate terminado bien (entrenador, salvaje, captura, huida) los eventos estándar hacen evolucionar por su cuenta a quien está listo. Si quieres pedir confirmación al jugador, sustituye `victory`, `wild_victory`, `caught` y `fled` ([cómo se hace](11-places-and-people.md#los-eventos-ya-listos)).

## Afecto

`friendship()` va de 0 a 255. Sube solo con cada nivel ganado, baja 1 cuando el Pokémon queda KO y un Pokémon recién nacido parte de al menos 120. Son [eventos estándar](11-places-and-people.md#los-eventos-ya-listos): puedes sustituirlos.

Para aumentarla con tus cosas (masajes, bayas, paseos) pasa por el servicio:

```cpp
game->friendship().change(player, 0, 5);
```

## Formas distintas

Una forma regional o alternativa es simplemente otra especie con su archivo. Las formas que aparecen solo en combate (con la lluvia, con una megapiedra, con pocos PS) se explican [aquí](09-your-content.md#formas-en-combate).

Ejemplos: `pokemon_factory_example`, `collection_example`.

Siguiente: [4. Entrenadores](04-trainers.md)
