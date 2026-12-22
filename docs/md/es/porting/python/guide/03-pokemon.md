# 3. Pokémon

[Italiano](../../../../it/porting/python/guide/03-pokemon.md) · [English](../../../../en/porting/python/guide/03-pokemon.md) · [Français](../../../../fr/porting/python/guide/03-pokemon.md) · [Índice](../00-index.md)

Un `Pokemon` es un objeto completo: tiene estadísticas, movimientos, experiencia, un estado de salud. Lo crea la fábrica, y después hablas con él directamente.

## En breve

| Quiero... | Uso |
|---|---|
| crear un Pokémon | `pokemon_factory.create("pikachu", 12)` |
| decidir sus detalles | `pokemon_factory.create(spec)` |
| hacerlo evolucionar | `evolutions.evolve(player, 0)` |
| subir la amistad | `friendship.change(player, 0, 5)` |
| curarlo | `pokemon.restore_fully()` |

- **Eventos que se lanzan:** `level_up`, `evolution`, `friendship_changed`
- **Puedes cambiar:** los efectos de niveles y evoluciones con los [eventos](02-events.md); los límites en `game.json`
- **Todos los detalles:** [servicios](../reference/02-pokemon-trainers.md), [modelo `Pokemon`](../reference/06-models.md)

## Crear uno

```python
factory = game.pokemon_factory
sencillo = factory.create("charmander", 5)
```

Si quieres decidir los detalles (un legendario, un regalo, el inicial del rival), rellena una `PokemonSpec`. Todo lo que no escribas se elige por ti.

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 12
spec.nickname = "Chispa"
spec.nature_id = "jolly"
spec.gender = pokelib.Gender.FEMALE
spec.shiny = True
spec.held_item_id = "oran_berry"
spec.moves = ["thunder_shock", "quick_attack"]
chispa = game.pokemon_factory.create(spec)
```

Puedes fijar también `ivs` y `ability_id`. Sin `moves`, conoce los últimos cuatro movimientos que la especie aprende hasta ese nivel.

## Leerlo (para las pantallas)

| Quieres mostrar | Llama a |
|---|---|
| nombre y especie | `nickname`, `species.id` |
| nivel y experiencia | `level`, `experience`, `experience_for_next_level` |
| salud | `hp`, `max_hp`, `is_fainted`, `status` |
| estadísticas | `stat(pokelib.Stat.ATTACK)`, `ivs`, `evs` |
| carácter | `nature`, `gender`, `ability_id`, `shiny` |
| movimientos | `moves` (id, PP actuales y máximos) |
| el resto | `held_item_id`, `friendship`, `original_trainer_id` |

Recuerda que son **ids**: el texto lo obtienes de la [localización](07-text-and-random.md).

## Salud y estado

```python
pokemon.take_damage(10)  # devuelve el daño realmente infligido
pokemon.heal(20)
pokemon.set_status(pokelib.Status.POISON)  # False si no puede recibirlo
pokemon.restore_fully()  # PS, estado y PP
```

- Un Pokémon tiene un solo estado a la vez: quemadura, congelación, parálisis, envenenamiento, envenenamiento grave o sueño.
- Algunos tipos son inmunes (un tipo Fuego no se quema). La lista está en los datos.
- Con 0 PS está debilitado; `revive(ps)` lo reanima.

## Experiencia, niveles y movimientos nuevos

En combate la experiencia llega sola. Fuera, la das tú:

```python
subida = pokemon.gain_experience(5000)
for movimiento in subida.learned_moves:
    ...  # anuncia: ha aprendido...
```

Si los cuatro huecos están llenos, el movimiento nuevo se queda **en espera**: pregunta al jugador qué hacer.

```python
while pokemon.pending_moves:
    movimiento = pokemon.pending_moves[0]
    if pokemon.can_forget_move(0):
        pokemon.learn_pending_move(movimiento, 0)  # en lugar del primero
    else:
        pokemon.discard_pending_move(movimiento)  # o renuncia
```

Los movimientos MO no se pueden olvidar: para eso está `can_forget_move`.

**Recordador de movimientos:** `relearnable_moves()` enumera los movimientos que el Pokémon podría recuperar. Haz de ello un personaje de tu juego y luego usa `learn_move` (hueco libre) o `replace_move(hueco, movimiento)`.

## Evolución

Para los Pokémon del equipo usa el servicio `evolutions`: hace evolucionar, marca la especie en la Pokédex y ejecuta el evento `evolution`.

```python
evoluciones = game.evolutions
nueva = evoluciones.pending(player, 0)  # ¿puede evolucionar por nivel?
if nueva:
    # muestra la animación, deja cancelar
    evoluciones.evolve(player, 0)
evoluciones.evolve_to(player, 0, "raichu")  # la especie la decides tú
```

Para las piedras usa el [objeto](05-items.md). Con el Pokémon en la mano puedes preguntar también por los demás desencadenantes: `item_evolution("fire_stone")` y `friendship_evolution("night")`. La evolución por intercambio la aplica el [servicio de intercambios](04-trainers.md#intercambios).

**Atención:** después de un combate terminado bien (entrenador, salvaje, captura, huida) los eventos estándar hacen evolucionar por su cuenta a quien está listo. Si quieres pedir confirmación al jugador, sustituye `victory`, `wild_victory`, `caught` y `fled` ([cómo se hace](11-places-and-people.md#los-eventos-ya-listos)).

## Afecto

`friendship` va de 0 a 255. Sube solo con cada nivel ganado, baja 1 cuando el Pokémon queda KO y un Pokémon recién nacido parte de al menos 120. Son [eventos estándar](11-places-and-people.md#los-eventos-ya-listos): puedes sustituirlos.

Para aumentarla con tus cosas (masajes, bayas, paseos) pasa por el servicio:

```python
game.friendship.change(player, 0, 5)
```

## Formas distintas

Una forma regional o alternativa es simplemente otra especie con su archivo. Las formas que aparecen solo en combate (con la lluvia, con una megapiedra, con pocos PS) se explican [aquí](09-your-content.md#formas-en-combate).

Ejemplos: `pokemon_factory_example`, `collection_example`.

Siguiente: [4. Entrenadores](04-trainers.md)
