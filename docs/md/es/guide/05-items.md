# 5. Objetos y mochila

[Italiano](../../it/guide/05-items.md) · [English](../../en/guide/05-items.md) · [Français](../../fr/guide/05-items.md) · [Índice](../00-index.md)

## En breve

| Quiero... | Uso |
|---|---|
| añadir a la mochila | `player.bag().add("potion", 3)` |
| saber si sirve para algo | `itemService().canUse(item, pokemon)` |
| usarlo con un miembro | `itemService().useOnParty(player, "potion", 0)` |
| hacer que lo lleve equipado | `pokemon.setHeldItem("leftovers")` |

- **Eventos que se lanzan:** `item_used`, y si hace falta `level_up` y `evolution`
- **Puedes cambiar:** objetos nuevos en `items/*.json`
- **Todos los detalles:** [`itemService()`](../reference/02-pokemon-trainers.md)

## La mochila

```cpp
player.bag().add("potion", 3);   // dice cuántas han entrado de verdad
player.bag().remove("potion");   // false si no tienes suficientes
player.bag().count("potion");
player.bag().has("town_map");   // cómodo para los objetos clave
```

Para el menú de la mochila, pide un **bolsillo** cada vez:

```cpp
for (const auto& entrada : player.bag().pocket(pokelib::ItemCategory::Medicine))
    std::cout << game->localization().text("item." + entrada.itemId) << " x" << entrada.quantity
              << '\n';
```

Los bolsillos son: `Medicine`, `Ball`, `Machine` (MT), `HiddenMachine` (MO), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Usar un objeto

```cpp
auto& items = game->itemService();
const pokelib::ItemData& pocion = game->data().item("potion");

if (items.canUse(pocion, pokemon)) {
    const auto resultado = items.useFromBag(player.bag(), "potion", pokemon);
    for (const std::string& mensaje : resultado.messages)
        std::cout << mensaje << '\n';
}
```

- `canUse` no cambia nada: úsalo para atenuar las opciones inútiles.
- `useFromBag` consume el objeto **solo si ha hecho algo**.
- Los mensajes ya están traducidos.
- `resultado.levelUp` y `resultado.evolvedInto` te dicen si debes mostrar una animación.

Para un Pokémon del equipo, durante el juego, prefiere `useOnParty`: hace lo mismo y ejecuta también los eventos (`item_used`, `level_up`, `evolution`).

```cpp
const auto resultado = game->itemService().useOnParty(player, "rare_candy", 0);
```

**MT y MO solo para quien puede:** una MT o una MO se puede usar con un Pokémon solo si su especie enumera el movimiento en `machines` (mira [Tus contenidos](09-your-content.md#especies)). Comprueba antes con `pokemon.canLearnByMachine("thunderbolt")` o con `itemService().canUse`: te dice `false` si la especie no puede aprenderlo, si ya lo sabe o si no tiene sitio y no has elegido un movimiento que olvidar.

Algunos objetos requieren elegir un movimiento (Éter, Más PP, una MT en un Pokémon con cuatro movimientos):

```cpp
pokelib::ItemUseContext eleccion;
eleccion.moveSlot = 1;          // qué movimiento recargar
eleccion.replaceMoveSlot = 3;   // qué movimiento olvidar
game->itemService().useFromBag(player.bag(), "ether", pokemon, eleccion);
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

```cpp
pokemon.setHeldItem("leftovers");   // Restos
pokemon.setHeldItem("");            // quitar
```

Actúan solos en combate: bayas que se comen en el momento justo, Restos, Carbón, Cinta Elegida, Esfera Vida, Cinta Focus, Repartir Experiencia y así sucesivamente. Mover un objeto entre la mochila y el Pokémon es tarea de tu menú (`remove` y luego `setHeldItem`).

Comprar y vender: [tiendas](11-places-and-people.md#tiendas).

Ejemplo: `item_service_example`.

Siguiente: [6. Combates](06-battles.md)
