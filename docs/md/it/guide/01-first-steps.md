# 1. Primi passi

[English version](../../en/guide/01-first-steps.md) · [Indice](../00-index.md)

## Cosa fa la libreria e cosa fai tu

| Ci pensa Pokélib | Ci pensi tu |
|---|---|
| statistiche, esperienza, evoluzioni | grafica, animazioni, suoni |
| tutta la lotta, turno per turno | i menu in cui il giocatore sceglie |
| collisioni, porte, incontri selvatici | la telecamera e i comandi |
| negozi, quest, salvataggi | quando e come mostrare tutto |

Non devi scrivere regole né il ciclo delle lotte. Fornisci due cose: le **decisioni** del giocatore e la **presentazione** di quello che succede.

## L'idea in un minuto

**Pokélib decide, tu chiedi e disegni.** Tutto il tuo codice sta in quattro posti:

| Tu scrivi | Serve a | Obbligatorio? |
|---|---|---|
| il ciclo di gioco | leggere i tasti, chiamare un servizio, disegnare | sì ([12](12-game-loop.md)) |
| `IBattleController` e `IBattleObserver`, oppure una sessione | scegliere le mosse e mostrare la lotta | sì ([6](06-battles.md)) |
| i tuoi dati JSON | mappe, città, negozi, allenatori, quest, starter, testi | sì per il mondo: `data/` ha le 151 specie, le mosse e le regole, ma nessun contenuto di gioco ([9](09-your-content.md)) |
| i tuoi eventi | cambiare cosa succede in un momento del gioco | no ([2](02-events.md)) |

Ogni azione segue la stessa strada:

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

**Chiedi** se si può, **fai**, e la libreria esegue l'[evento](02-events.md) che contiene la regola.

## Cosa serve

Un compilatore C++23 (provato con GCC 15, per ora solo Linux), CMake 3.25+, Conan 2 (porta `nlohmann_json`) e Ninja.

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## Collegarla al tuo gioco

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(mio_gioco main.cpp)
target_link_libraries(mio_gioco PRIVATE pokelib::pokelib)
```

In alternativa, `cmake --install` e poi `find_package(pokelib 0.1 REQUIRED)`.

## Il contesto di gioco

Tutto parte da un solo oggetto:

```cpp
pokelib::GameOptions options;
options.language = "it";   // se non lo scrivi è "en"
options.randomSeed = 42;   // toglilo per avere partite sempre diverse
auto game = pokelib::createGameContext(options);
```

`game` è il tuo punto di accesso a tutto: gli chiedi un **servizio** e lo usi. All'avvio carica e controlla i dati; se un file è sbagliato lancia `pokelib::DataError` dicendoti quale file e quale campo.

> **Regola da ricordare:** tieni vivo `game` finché usi qualcosa che ne è uscito (Pokémon, giocatori, lotte).

## Il primo programma

Un giocatore, uno starter e il suo nome a schermo:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "Rosso");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Lv. "
              << starter.level() << "  PS " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

Qui ci sono già le tre mosse che ripeterai sempre: **chiedi un servizio**, **chiamalo**, **traduci il risultato** prima di mostrarlo.

`state` è la tua partita: dentro ci sono il giocatore, il tempo di gioco, l'orologio del mondo e le impostazioni. È quello che salverai.

## I servizi

| Servizio | A cosa serve | Cap. |
|---|---|---|
| `pokemonFactory()` | creare Pokémon | [3](03-pokemon.md) |
| `trainerFactory()` | creare giocatore e allenatori | [4](04-trainers.md) |
| `breeding()`, `pokemonTrade()` | pensione, uova, scambi | [4](04-trainers.md) |
| `evolutions()`, `friendship()`, `gifts()` | evoluzioni, amicizia, Pokémon regalati | [3](03-pokemon.md), [4](04-trainers.md) |
| `events()` | [cambiare le regole del gioco](02-events.md) | [2](02-events.md) |
| `itemService()` | usare strumenti | [5](05-items.md) |
| `battleEngine()`, `battleSessions()`, `battleAis()` | lotte e IA | [6](06-battles.md) |
| `localization()`, `random()` | testo e numeri casuali | [7](07-text-and-random.md) |
| `saveService()`, `saveSlots(cartella)` | salvataggi | [8](08-saving.md) |
| `data()` | leggere specie, mosse, strumenti... | [9](09-your-content.md) |
| `world()`, `encounters()` | mappe e selvatici | [10](10-world.md) |
| `timeOfDay()`, `clock()`, `defeat()` | ora del giorno, orologio, sconfitta | [10](10-world.md) |
| `shops()`, `center()` | negozi, cure, PC | [11](11-places-and-people.md) |
| `trainerEncounters()`, `interactions()` | allenatori, persone, oggetti a terra | [11](11-places-and-people.md) |
| `story()`, `quests()`, `events()`, `descriptiveEvents()` | la storia | [11](11-places-and-people.md) |
| `exploration()` | «ho premuto su»: fa tutto lui | [12](12-game-loop.md) |

## Errori

| Eccezione | Quando |
|---|---|
| `DataError` | dati mancanti o sbagliati, id sconosciuto |
| `SaveError` | salvataggio illeggibile o non scrivibile |
| `WorldError` | hai chiesto una cosa impossibile (curare fuori da un Centro) |

Quasi ogni azione che può fallire ha una domanda da fare prima (`canEnter`, `canUse`, `canBuy`...): usala per accendere e spegnere le voci dei menu.

## Se ti perdi

In `examples/` c'è un piccolo programma eseguibile per ogni funzione, e in `game_template/` un gioco completo da cui copiare.

Avanti: [2. Eventi](02-events.md)
