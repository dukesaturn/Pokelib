# Documentación de Pokélib

[Italiano](../it/00-index.md) · [English](../en/00-index.md) · [Français](../fr/00-index.md)

Pokélib es el motor de reglas de un juego Pokémon. Sabe cómo se calcula el daño, cuándo evoluciona un Pokémon, qué pasa si caminas por la hierba alta o pierdes un combate. **No dibuja nada y no lee el teclado**: eso es cosa de tu juego.

El pacto es siempre el mismo:

```mermaid
flowchart LR
    giocatore["El jugador pulsa una tecla"] --> gioco["Tu juego"]
    gioco -- "pregunta" --> lib["Pokélib"]
    lib -- "responde con datos" --> gioco
    gioco --> schermo["Dibujos, sonidos, menús"]
```

## La guía

Los capítulos siguen el orden en que un juego va tomando forma. Puedes leerlos de corrido o saltar al que necesites.

| # | Capítulo | Léelo cuando quieras... |
|---|---|---|
| 0 | [Cómo razona la biblioteca](guide/00-concepts.md) | entender contexto, datos, modelos, servicios, eventos y `GameState` |
| 1 | [Primeros pasos](guide/01-first-steps.md) | conectar la biblioteca y entender cómo se usa |
| 2 | [Eventos: las reglas del juego](guide/02-events.md) | cambiar lo que ocurre, sin tocar la biblioteca |
| 3 | [Pokémon](guide/03-pokemon.md) | crear Pokémon, hacerlos crecer y evolucionar |
| 4 | [Entrenadores, PC, Pokédex, intercambios y huevos](guide/04-trainers.md) | dar Pokémon a alguien |
| 5 | [Objetos y mochila](guide/05-items.md) | pociones, balls, MT, objetos equipados |
| 6 | [Combates](guide/06-battles.md) | hacer combatir |
| 7 | [Texto, idiomas y azar](guide/07-text-and-random.md) | escribir en pantalla en el idioma correcto |
| 8 | [Guardar y cargar](guide/08-saving.md) | no perder el progreso |
| 9 | [Tus contenidos](guide/09-your-content.md) | inventar especies, movimientos, mapas y todo lo demás |
| 10 | [El mundo](guide/10-world.md) | caminar, entrar en las casas, encontrar Pokémon salvajes |
| 11 | [Personas, lugares e historia](guide/11-places-and-people.md) | tiendas, Centros, entrenadores, misiones, escenas |
| 12 | [El bucle de juego](guide/12-game-loop.md) | juntarlo todo |
| 13 | [El editor de datos](guide/13-data-editor.md) | crear contenidos sin escribir JSON |

Cada capítulo empieza con **En breve**: las llamadas que necesitas, los eventos que se lanzan y lo que puedes cambiar. Si tienes prisa, lee el 0, el 2 y el 12.

## Referencia

La [referencia](reference/00-index.md) enumera servicios, modelos y eventos: qué hacen, qué puedes hacer con ellos y qué puedes sustituir.

## «Quiero...»

| Quiero... | Ve a |
|---|---|
| reaccionar cuando ocurra algo | [eventos](guide/02-events.md) |
| entender por qué no se lanza un evento | [lista](guide/02-events.md#por-qué-no-se-lanza-mi-evento) |
| hacer que se elija el inicial | [eventos](guide/11-places-and-people.md#eventos) |
| un líder de gimnasio que da una medalla | [entrenadores en el mapa](guide/11-places-and-people.md#entrenadores-en-el-mapa) |
| un camino bloqueado hasta que ocurra algo | [flags de historia](guide/11-places-and-people.md#flags-de-historia) |
| combates dobles | [varios Pokémon por lado](guide/06-battles.md#combates-dobles-y-más) |
| combates dentro de un juego por fotogramas | [sesiones de combate](guide/06-battles.md#combates-en-un-juego-por-fotogramas) |
| un equipo inicial distinto | [partida nueva](guide/12-game-loop.md#la-partida-nueva) |
| cambiar lo que ocurre al perder | [eventos](guide/02-events.md#tu-primer-evento) |
| una IA solo mía | [IA](guide/06-battles.md#el-rival-la-ia) |

## Más

- Usar Pokélib desde Python: [visión general](porting/python/01-python.md), [guía y referencia](porting/python/00-index.md), API ([servicios](porting/python/03-python-api-services.md), [modelos](porting/python/04-python-api-model.md), [datos y enums](porting/python/05-python-api-data.md)), [ejemplos y pruebas](porting/python/06-python-examples.md)
- Para quien modifica la propia biblioteca: [arquitectura](01-architecture.md), [core](core/00-index.md)
