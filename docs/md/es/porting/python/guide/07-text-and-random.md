# 7. Texto, idiomas y azar

[Italiano](../../../../it/porting/python/guide/07-text-and-random.md) · [English](../../../../en/porting/python/guide/07-text-and-random.md) · [Français](../../../../fr/porting/python/guide/07-text-and-random.md) · [Índice](../00-index.md)

## En breve

| Quiero... | Uso |
|---|---|
| un texto traducido | `localization.text("move.ember")` |
| cambiar de idioma | `localization.set_language("es")` |
| tirar un dado | `random.next_int(1, 6)` |

- **Eventos que se lanzan:** ninguno
- **Puedes cambiar:** textos en `locales/*.json`; el seed con `random_seed`
- **Todos los detalles:** [textos y azar](../reference/01-context-data.md)

## Entran ids, sale texto

En el código no hay frases para el jugador. Los objetos te dan ids (`charmander`, `ember`), y la localización los traduce.

```python
loc = game.localization

loc.text("species." + pokemon.species.id)
loc.text("move.thunderbolt")
loc.text("message.item.hp_restored", pokemon="Pikachu", amount="20")

loc.language = "en"    # cambias cuando quieras
```

Para el menú de idiomas: `loc.languages()` y `loc.language_name("es")`.

## Las claves

| Qué | Clave |
|---|---|
| especie, movimiento, objeto | `species.<id>`, `move.<id>`, `item.<id>` |
| descripción de la especie, grupo huevo | `species_description.<id>`, `egg_group.<id>` |
| habilidad | `ability.<id>`, `ability_description.<id>` |
| tipo, naturaleza, estadística, estado, sexo | `type.<id>`, `nature.<id>`, `stat.<id>`, `status.<id>`, `gender.<id>` |
| bolsillos de la mochila | `category.<id>` |
| mapas, edificios, tiles | `map.name.<id>`, `building.name.<id>`, `building_kind.<tipo>`, `tile.<id>` |
| hora del día, clima, campo | `time_of_day.<id>`, `weather.<id>`, `terrain.<id>` |
| entrenadores | `trainer.name.<id>`, `trainer_class.<clase>` |
| misiones | `quest.name.<id>`, `quest.description.<id>`, `quest.objective.<id>.<hito>` |
| tiendas | `shop.name.<id>` |

Puedes añadir **tus propias claves** (menús, diálogos) en los mismos archivos y leerlas con `text`.

Si falta una clave en el idioma elegido se usa el inglés; si falta también allí, ves la clave en pantalla. Ningún fallo, y el error salta a la vista.

## Azar

Todo el azar pasa por un único servicio. Úsalo también para tus cosas:

```python
azar = game.random
azar.next_int(1, 6)  # extremos incluidos
azar.chance(25)  # verdadero una vez de cada cuatro
azar.next_double()  # entre 0 y 1
```

Con el mismo `random_seed` y las mismas elecciones, la partida se repite idéntica: valioso para tests, replays y para reproducir un bug.

Ejemplos: `localization_example`, `random_example`.

Siguiente: [8. Guardar](08-saving.md)
