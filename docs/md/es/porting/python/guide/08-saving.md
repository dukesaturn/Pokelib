# 8. Guardar y cargar

[Italiano](../../../../it/porting/python/guide/08-saving.md) · [English](../../../../en/porting/python/guide/08-saving.md) · [Français](../../../../fr/porting/python/guide/08-saving.md) · [Índice](../00-index.md)

## En breve

| Quiero... | Uso |
|---|---|
| guardar | `save_service.save_game(state, file)` |
| cargar | `save_service.load_state(file)` |
| varios slots | `save_slots("saves").list()` |
| datos tuyos | `state.set_setting("clave", "valor")` |

- **Eventos que se lanzan:** `game_saved`, `game_loaded`
- **Puedes cambiar:** dónde escribir, con `serialize`; el formato no
- **Todos los detalles:** [guardados](../reference/01-context-data.md)

## Una línea para guardar, una para cargar

```python
game.save_service.save(state, "guardado.json")
reanudada = game.save_service.load_state("guardado.json")
```

Se guarda todo: equipo, PC, mochila, dinero, medallas, Pokédex, guardería, posición, arbustos cortados, flags de historia, misiones, tiempo de juego, reloj y ajustes. Los NPC no hacen falta: se reconstruyen a partir de los datos. **El combate en curso no se guarda**: guarda antes o después.

La escritura es atómica: si se va la luz, el archivo antiguo queda intacto.

Si quieres reaccionar al guardado (un mensaje, un sonido) usa `save_game`: escribe el mismo archivo y ejecuta el evento `game_saved`.

```python
game.save_service.save_game(state, "guardado.json")
```

`save` y los slots no ejecutan el evento. Al cargar se lanza siempre `game_loaded`.

## Varios slots

Para el clásico menú «Continuar / Partida nueva»:

```python
slot = game.save_slots("guardados")
slot.save("uno", state)

for info in slot.list():  # del más reciente
    if not info.valid:
        continue  # info.error dice por qué
    print(f"{info.slot}: {info.summary.player_name}, medallas {info.summary.badges}")

cargada = slot.load("uno")
slot.remove("uno")
```

`list()` no carga las partidas: lee solo el resumen (nombre, dinero, medallas, equipo, capturados, tiempo, mapa). Los nombres de los slots son de 1 a 32 letras, cifras, `_` o `-`.

## Tus ajustes

`GameState` tiene un pequeño diccionario para lo que quieras recordar:

```python
state.set_setting("velocidad_texto", "alta")
state.setting("velocidad_texto", "normal")  # "normal" si no existe
```

## Cuando algo va mal

```python
try:
    partida = game.save_service.load_state("save.json")
except pokelib.SaveError as error:
    print(error)    # dice qué campo está mal
```

El archivo se comprueba entero: un guardado manipulado o con contenidos que ya no existen se rechaza, no se carga a medias. Cuidado si **quitas** especies, movimientos u objetos de los datos después de publicar el juego.

Los guardados de las versiones anteriores del formato (de la 1 a la 5) se siguen leyendo.

## Sin archivo

Para la nube o una consola con sus propias API, trabaja con cadenas:

```python
texto = game.save_service.serialize(state)
reanudada = game.save_service.deserialize_state(texto)
```

Ejemplos: `save_service_example`, `save_slots_example`, `game_state_example`.

Siguiente: [9. Tus contenidos](09-your-content.md)
