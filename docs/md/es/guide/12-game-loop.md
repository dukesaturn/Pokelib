# 12. El bucle de juego

[Italiano](../../it/guide/12-game-loop.md) · [English](../../en/guide/12-game-loop.md) · [Français](../../fr/guide/12-game-loop.md) · [Índice](../00-index.md)

Has visto las piezas. Ahora las juntamos. Un juego Pokémon hace siempre lo mismo:

```mermaid
flowchart TD
    input["Comando del jugador"] --> tipo{"¿Flecha o acción?"}
    tipo -- flecha --> step["exploration().step"]
    tipo -- acción --> confirm["exploration().confirm"]
    step --> lotta{"¿Entrenador o salvajes?"}
    lotta -- sí --> sessione["sesión de combate"]
    lotta -- no --> disegna["exploration().view y dibuja"]
    confirm --> disegna
    sessione --> disegna
```

## En breve

| Quiero... | Uso |
|---|---|
| una flecha | `exploration().step(state, direccion)` |
| la tecla de acción | `exploration().confirm(state)` |
| qué dibujar | `exploration().view(player)` |
| empezar | `newGame("player", "Rojo")` |

- **Eventos que se lanzan:** los de mundo, combate y lugares; `new_game` al principio
- **Puedes cambiar:** cada regla con los [eventos](02-events.md)
- **Todos los detalles:** [`exploration()`](../reference/04-world.md)

## Dos llamadas para la exploración

Con `exploration()` no tienes que combinar a mano movimiento, puertas, eventos, entrenadores y salvajes.

**Flecha pulsada:**

```cpp
const pokelib::StepResult paso = game->exploration().step(state, pokelib::Direction::Up);
if (paso.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "hace falta " + paso.requiredMove */
}
if (paso.event)
    game->localization().text(paso.event->textKey);   // evento ya ejecutado
if (paso.trainerId) {
    auto combate = game->battleSessions().trainer(state.player(), *paso.trainerId);
} else if (paso.wildEncounter()) {
    auto combate = game->battleSessions().wild(state.player(), paso.wild);
}
```

(La sesión hay que conservarla mientras dure el combate: en el ejemplo, guárdala en una variable de tu juego.)

`step` entra en las casas cuando llegas a la puerta, sale cuando bajas desde la entrada, ejecuta los eventos, comprueba si te han visto y tira los encuentros. Para los entrenadores no inicia el combate: te lo dice y nada más.

**Tecla de acción:**

```cpp
const pokelib::ConfirmResult accion = game->exploration().confirm(state);

switch (accion.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(accion.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // accion.itemId, accion.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // mochila llena: ha ido al PC
    // no cabe en ningún sitio: se queda en el suelo
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(accion.textKey);
        break;
    default:
        break;   // puerta, o nada
}
```

## Una llamada para dibujar

```cpp
const pokelib::WorldView vista = game->exploration().view(state.player());
vista.tiles;       // ids de los tiles, fila a fila: tiles[y * width + x]
vista.buildings;   // posición, tamaño, puerta, fachada
vista.trainers;    // quién y hacia dónde mira (también talkers y pickups)
vista.player;      // dónde estás
vista.canEnter;    // y canLeave, canHeal: para las sugerencias en pantalla
```

Dentro de un interior `vista.interior` es verdadero y `vista.roomKind` dice qué sala es. La vista es una fotografía: pídela de nuevo después de cada cambio.

## La partida nueva

`game->newGame("player", nombre)` ejecuta el evento `new_game`, que lee `config/newgame.json`:

```json
{
  "party": [
    { "species": "charmander", "level": 5 }
  ],
  "bag": { "potion": 5, "poke_ball": 10 },
  "money": 3000,
  "flags": ["has_starter"],
  "map": "dawnbrook",
  "x": 16,
  "y": 12,
  "facing": "down"
}
```

Todo es opcional. Sin `map` se parte de la posición inicial del mundo.

## Un juego entero, en pequeño

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rojo");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto piloto = createAiController(game->battleAis().create("greedy"));

    for (char tecla; std::cin >> tecla && tecla != 'q';) {
        const Direction dir = tecla == 'w'   ? Direction::Up
                              : tecla == 's' ? Direction::Down
                              : tecla == 'a' ? Direction::Left
                                             : Direction::Right;
        StepResult paso = game->exploration().step(state, dir);
        std::optional<BattleOutcome> resultado;
        if (paso.trainerId) {
            resultado =
                game->trainerEncounters().challenge(state.player(), *paso.trainerId, *piloto);
        } else if (paso.wildEncounter()) {
            resultado = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), paso.wild), *piloto);
            game->exploration().finishWild(state.player(), *resultado, paso.wild);
        }
        if (resultado)
            game->defeat().resolve(state.player(), *resultado);

        game->clock().advance(state, 1);
        const WorldView vista = game->exploration().view(state.player());
        std::cout << vista.mapId << ' ' << vista.player.at.x << ',' << vista.player.at.y
                  << '\n';
    }
    game->saveService().save(state, "guardado.json");
}
```

Sustituye el teclado por tu entrada, `piloto` por tus menús y la impresión por tus gráficos: la estructura sigue siendo esta.

## Cambiar las reglas estándar

Cómo empieza una partida, qué ocurre cuando ganas o pierdes: son [eventos](02-events.md). Sustitúyelos **antes** de llamar a `newGame`.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class InicioConEevee final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<InicioConEevee>());
pokelib::GameState partida = game->newGame("player", "Rojo");
```

## El juego de ejemplo

`game_template/` es un juego 3D completo sobre raylib: `game_template/logic/` usa Pokélib y prepara lo que hay que mostrar, `game_template/engine/` solo dibuja. Es un buen modelo que copiar.

Ejemplos: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Siguiente: [13. El editor de datos](13-data-editor.md)
