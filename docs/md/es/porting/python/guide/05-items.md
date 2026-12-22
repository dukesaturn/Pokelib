# 5. Objetos y mochila

[Italiano](../../../../it/porting/python/guide/05-items.md) · [English](../../../../en/porting/python/guide/05-items.md) · [Français](../../../../fr/porting/python/guide/05-items.md) · [Índice](../00-index.md)

## En breve

| Quiero... | Uso |
|---|---|
| añadir a la mochila | `player.bag.add("potion", 3)` |
| saber si sirve para algo | `item_service.can_use(item, pokemon)` |
| usarlo con un miembro | `item_service.use_on_party(player, "potion", 0)` |
| hacer que lo lleve equipado | `pokemon.set_held_item("leftovers")` |

- **Eventos que se lanzan:** `item_used`, y si hace falta `level_up` y `evolution`
- **Puedes cambiar:** objetos nuevos en `items/*.json`
- **Todos los detalles:** [`item_service`](../reference/02-pokemon-trainers.md)

## La mochila

```python
player.bag.add("potion", 3)  # dice cuántas han entrado de verdad
player.bag.remove("potion")  # False si no tienes suficientes
player.bag.count("potion")
player.bag.has("town_map")  # cómodo para los objetos clave
```

Para el menú de la mochila, pide un **bolsillo** cada vez:

```python
for entrada in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + entrada.item_id)

    print(f"{name} x{entrada.quantity}")
```

Los bolsillos son: `Medicine`, `Ball`, `Machine` (MT), `HiddenMachine` (MO), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Usar un objeto

```python
items = game.item_service
pocion = game.data.item("potion")

if items.can_use(pocion, pokemon):
    resultado = items.use_from_bag(player.bag, "potion", pokemon)
    for mensaje in resultado.messages:
        print(mensaje)
```

- `can_use` no cambia nada: úsalo para atenuar las opciones inútiles.
- `use_from_bag` consume el objeto **solo si ha hecho algo**.
- Los mensajes ya están traducidos.
- `resultado.level_up` y `resultado.evolved_into` te dicen si debes mostrar una animación.

Para un Pokémon del equipo, durante el juego, prefiere `use_on_party`: hace lo mismo y ejecuta también los eventos (`item_used`, `level_up`, `evolution`).

```python
resultado = game.item_service.use_on_party(player, "rare_candy", 0)
```

**MT y MO solo para quien puede:** una MT o una MO se puede usar con un Pokémon solo si su especie enumera el movimiento en `machines` (mira [Tus contenidos](09-your-content.md#especies)). Comprueba antes con `pokemon.can_learn_by_machine("thunderbolt")` o con `item_service.can_use`: te dice `false` si la especie no puede aprenderlo, si ya lo sabe o si no tiene sitio y no has elegido un movimiento que olvidar.

Algunos objetos requieren elegir un movimiento (Éter, Más PP, una MT en un Pokémon con cuatro movimientos):

```python
eleccion = pokelib.ItemUseContext()
eleccion.move_slot = 1  # qué movimiento recargar
eleccion.replace_move_slot = 3  # qué movimiento olvidar
game.item_service.use_from_bag(player.bag, "ether", pokemon, eleccion)
```

## Qué puede hacer un objeto

Lo decides en su archivo JSON, sin código:

| Efecto | Ejemplo |
|---|---|
| devolver PS | Poción |
| curar un estado | Antídoto, Cura Total |
| reanimar | Revivir |
| devolver PP | Éter, Elixir |
| hacer subir de nivel | Caramelo Raro |
| dar puntos base | Proteína |
| aumentar los PP máximos | Más PP |
| hacer evolucionar | piedras |
| enseñar un movimiento | MT (se consume), MO (se queda) |
| capturar | las Ball (solo en combate) |

Otros objetos sirven para cosas distintas: las [cañas de pescar y los repelentes](10-world.md#pesca-y-repelentes), y los **equipados**.

## Objetos equipados

```python
pokemon.set_held_item("leftovers")  # Restos
pokemon.set_held_item("")  # quitar
```

Actúan solos en combate: bayas que se comen en el momento justo, Restos, Carbón, Cinta Elegida, Esfera Vida, Cinta Focus, Repartir Experiencia y así sucesivamente. Mover un objeto entre la mochila y el Pokémon es tarea de tu menú (`remove` y luego `set_held_item`).

Comprar y vender: [tiendas](11-places-and-people.md#tiendas).

Ejemplo: `item_service_example`.

Siguiente: [6. Combates](06-battles.md)
