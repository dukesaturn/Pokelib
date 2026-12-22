# 12. Il ciclo di gioco

[English version](../../en/guide/12-game-loop.md) · [Indice](../00-index.md)

Hai visto i pezzi. Ora li mettiamo insieme. Un gioco Pokémon fa sempre la stessa cosa:

```mermaid
flowchart TD
    input["Comando del giocatore"] --> tipo{"Freccia o azione?"}
    tipo -- freccia --> step["exploration().step"]
    tipo -- azione --> confirm["exploration().confirm"]
    step --> lotta{"Allenatore o selvatici?"}
    lotta -- sì --> sessione["sessione di lotta"]
    lotta -- no --> disegna["exploration().view e disegna"]
    confirm --> disegna
    sessione --> disegna
```

## In breve

| Voglio... | Uso |
|---|---|
| una freccia | `exploration().step(state, direzione)` |
| il tasto azione | `exploration().confirm(state)` |
| cosa disegnare | `exploration().view(player)` |
| iniziare | `newGame("player", "Rosso")` |

- **Eventi che partono:** quelli di mondo, lotta e posti; `new_game` all'inizio
- **Puoi cambiare:** ogni regola con gli [eventi](02-events.md)
- **Tutti i dettagli:** [`exploration()`](../reference/04-world.md)

## Due chiamate per l'esplorazione

Con `exploration()` non devi combinare a mano movimento, porte, eventi, allenatori e selvatici.

**Freccia premuta:**

```cpp
const pokelib::StepResult passo = game->exploration().step(state, pokelib::Direction::Up);
if (passo.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "serve " + passo.requiredMove */
}
if (passo.event)
    game->localization().text(passo.event->textKey);   // evento già eseguito
if (passo.trainerId) {
    auto lotta = game->battleSessions().trainer(state.player(), *passo.trainerId);
} else if (passo.wildEncounter()) {
    auto lotta = game->battleSessions().wild(state.player(), passo.wild);
}
```

(La sessione va conservata finché la lotta dura: nell'esempio tienila in una variabile del tuo gioco.)

`step` entra nelle case quando arrivi sulla porta, esce quando vai giù dall'ingresso, esegue gli eventi, controlla se ti hanno visto e tira gli incontri. Per gli allenatori non avvia la lotta: te lo dice e basta.

**Tasto azione:**

```cpp
const pokelib::ConfirmResult azione = game->exploration().confirm(state);

switch (azione.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(azione.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // azione.itemId, azione.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // zaino pieno: è finito nel PC
    // non c'entra da nessuna parte: resta a terra
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(azione.textKey);
        break;
    default:
        break;   // porta, o niente
}
```

## Una chiamata per disegnare

```cpp
const pokelib::WorldView vista = game->exploration().view(state.player());
vista.tiles;       // id dei tile, riga per riga: tiles[y * width + x]
vista.buildings;   // posizione, grandezza, porta, facciata
vista.trainers;    // chi e dove guarda (anche talkers e pickups)
vista.player;      // dove sei
vista.canEnter;    // e canLeave, canHeal: per i suggerimenti a schermo
```

Dentro un interno `vista.interior` è vero e `vista.roomKind` dice che stanza è. La vista è una fotografia: chiedila di nuovo dopo ogni cambiamento.

## La nuova partita

`game->newGame("player", nome)` esegue l'evento `new_game`, che legge `config/newgame.json`:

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

Tutto è facoltativo. Senza `map` si parte dalla posizione iniziale del mondo.

## Un gioco intero, in piccolo

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rosso");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto pilota = createAiController(game->battleAis().create("greedy"));

    for (char tasto; std::cin >> tasto && tasto != 'q';) {
        const Direction dir = tasto == 'w'   ? Direction::Up
                              : tasto == 's' ? Direction::Down
                              : tasto == 'a' ? Direction::Left
                                             : Direction::Right;
        StepResult passo = game->exploration().step(state, dir);
        std::optional<BattleOutcome> esito;
        if (passo.trainerId) {
            esito =
                game->trainerEncounters().challenge(state.player(), *passo.trainerId, *pilota);
        } else if (passo.wildEncounter()) {
            esito = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), passo.wild), *pilota);
            game->exploration().finishWild(state.player(), *esito, passo.wild);
        }
        if (esito)
            game->defeat().resolve(state.player(), *esito);

        game->clock().advance(state, 1);
        const WorldView vista = game->exploration().view(state.player());
        std::cout << vista.mapId << ' ' << vista.player.at.x << ',' << vista.player.at.y
                  << '\n';
    }
    game->saveService().save(state, "salvataggio.json");
}
```

Sostituisci la tastiera con il tuo input, `pilota` con i tuoi menu e la stampa con la tua grafica: la struttura resta questa.

## Cambiare le regole standard

Come inizia una partita, cosa succede quando vinci o perdi: sono [eventi](02-events.md). Sostituiscili **prima** di chiamare `newGame`.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class PartenzaConEevee final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<PartenzaConEevee>());
pokelib::GameState partita = game->newGame("player", "Rosso");
```

## Il gioco di esempio

`game_template/` è un gioco 3D completo su raylib: `game_template/logic/` usa Pokélib e prepara ciò che va mostrato, `game_template/engine/` disegna soltanto. È un buon modello da copiare.

Esempi: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Avanti: [13. L'editor dei dati](13-data-editor.md)
