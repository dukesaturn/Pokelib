# 8. Guardar y cargar

[Italiano](../../it/guide/08-saving.md) · [English](../../en/guide/08-saving.md) · [Français](../../fr/guide/08-saving.md) · [Índice](../00-index.md)

## En breve

| Quiero... | Uso |
|---|---|
| guardar | `saveService().saveGame(state, file)` |
| cargar | `saveService().loadState(file)` |
| varios slots | `saveSlots("saves")->list()` |
| datos tuyos | `state.setSetting("clave", "valor")` |

- **Eventos que se lanzan:** `game_saved`, `game_loaded`
- **Puedes cambiar:** dónde escribir, con `serialize`; el formato no
- **Todos los detalles:** [guardados](../reference/01-context-data.md)

## Una línea para guardar, una para cargar

```cpp
game->saveService().save(state, "guardado.json");
pokelib::GameState reanudada = game->saveService().loadState("guardado.json");
```

Se guarda todo: equipo, PC, mochila, dinero, medallas, Pokédex, guardería, posición, arbustos cortados, flags de historia, misiones, tiempo de juego, reloj y ajustes. Los NPC no hacen falta: se reconstruyen a partir de los datos. **El combate en curso no se guarda**: guarda antes o después.

La escritura es atómica: si se va la luz, el archivo antiguo queda intacto.

Si quieres reaccionar al guardado (un mensaje, un sonido) usa `saveGame`: escribe el mismo archivo y ejecuta el evento `game_saved`.

```cpp
game->saveService().saveGame(state, "guardado.json");
```

`save` y los slots no ejecutan el evento. Al cargar se lanza siempre `game_loaded`.

## Varios slots

Para el clásico menú «Continuar / Partida nueva»:

```cpp
auto slot = game->saveSlots("guardados");
slot->save("uno", state);

for (const pokelib::SaveSlotInfo& info : slot->list()) {   // del más reciente
    if (!info.valid)
        continue;   // info.error dice por qué
    std::cout << info.slot << ": " << info.summary.playerName << ", medallas "
              << info.summary.badges << '\n';
}

pokelib::GameState cargada = slot->load("uno");
slot->remove("uno");
```

`list()` no carga las partidas: lee solo el resumen (nombre, dinero, medallas, equipo, capturados, tiempo, mapa). Los nombres de los slots son de 1 a 32 letras, cifras, `_` o `-`.

## Tus ajustes

`GameState` tiene un pequeño diccionario para lo que quieras recordar:

```cpp
state.setSetting("velocidad_texto", "alta");
state.setting("velocidad_texto", "normal");   // "normal" si no existe
```

## Cuando algo va mal

```cpp
try {
    auto partida = game->saveService().loadState("guardado.json");
} catch (const pokelib::SaveError& error) {
    std::cerr << error.what() << '\n';   // dice qué campo está mal
}
```

El archivo se comprueba entero: un guardado manipulado o con contenidos que ya no existen se rechaza, no se carga a medias. Cuidado si **quitas** especies, movimientos u objetos de los datos después de publicar el juego.

Los guardados de las versiones anteriores del formato (de la 1 a la 5) se siguen leyendo.

## Sin archivo

Para la nube o una consola con sus propias API, trabaja con cadenas:

```cpp
const std::string texto = game->saveService().serialize(state);
auto reanudada = game->saveService().deserializeState(texto);
```

Ejemplos: `save_service_example`, `save_slots_example`, `game_state_example`.

Siguiente: [9. Tus contenidos](09-your-content.md)
