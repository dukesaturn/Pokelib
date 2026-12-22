# 1. Primi passi

[English version](../../../../en/porting/python/guide/01-first-steps.md) · [Indice](../00-index.md)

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
| `BattleController` e `BattleObserver`, oppure una sessione | scegliere le mosse e mostrare la lotta | sì ([6](06-battles.md)) |
| i tuoi dati JSON | mappe, città, negozi, allenatori, quest, starter, testi | sì per il mondo: `data/` ha le 151 specie, le mosse e le regole, ma nessun contenuto di gioco ([9](09-your-content.md)) |
| i tuoi eventi | cambiare cosa succede in un momento del gioco | no ([2](02-events.md)) |

Ogni azione segue la stessa strada:

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

**Chiedi** se si può, **fai**, e la libreria esegue l'[evento](02-events.md) che contiene la regola.

## Cosa serve

Un compilatore C++23 (provato con GCC 15, per ora solo Linux), CMake 3.25+, Conan 2, Ninja e Python 3.10 o successivo con gli header di sviluppo. Il C++ si compila una volta; dopo scrivi solo Python.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## Usarla nel tuo gioco

Il pacchetto viene creato in `porting/Python/build/Release/python/pokelib`. Metti la cartella che lo contiene nel percorso di ricerca e importalo:

```bash
export PYTHONPATH=$PWD/build/Release/python
python mio_gioco.py
```

Il pacchetto include anche `_native.pyi` e `py.typed`: gli editor completano i nomi e controllano i tipi. Come i nomi C++ diventano nomi Python: [Python](../01-python.md).

## Il contesto di gioco

Tutto parte da un solo oggetto:

```python
game = pokelib.create_game_context(language="it", random_seed=42)
```

`game` è il tuo punto di accesso a tutto: gli chiedi un **servizio** e lo usi. All'avvio carica e controlla i dati; se un file è sbagliato lancia `pokelib.DataError` dicendoti quale file e quale campo.

> **Regola da ricordare:** tieni vivo `game` finché usi qualcosa che ne è uscito (Pokémon, giocatori, lotte).

## Il primo programma

Un giocatore, uno starter e il suo nome a schermo:

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "Rosso")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Lv. {starter.level}  HP {starter.hp}/{starter.max_hp}")
```

Qui ci sono già le tre mosse che ripeterai sempre: **chiedi un servizio**, **chiamalo**, **traduci il risultato** prima di mostrarlo.

`state` è la tua partita: dentro ci sono il giocatore, il tempo di gioco, l'orologio del mondo e le impostazioni. È quello che salverai.

## I servizi

| Servizio | A cosa serve | Cap. |
|---|---|---|
| `pokemon_factory` | creare Pokémon | [3](03-pokemon.md) |
| `trainer_factory` | creare giocatore e allenatori | [4](04-trainers.md) |
| `breeding`, `pokemon_trade` | pensione, uova, scambi | [4](04-trainers.md) |
| `evolutions`, `friendship`, `gifts` | evoluzioni, amicizia, Pokémon regalati | [3](03-pokemon.md), [4](04-trainers.md) |
| `events` | [cambiare le regole del gioco](02-events.md) | [2](02-events.md) |
| `item_service` | usare strumenti | [5](05-items.md) |
| `battle_engine`, `battle_sessions`, `battle_ais` | lotte e IA | [6](06-battles.md) |
| `localization`, `random` | testo e numeri casuali | [7](07-text-and-random.md) |
| `save_service`, `save_slots(cartella)` | salvataggi | [8](08-saving.md) |
| `data` | leggere specie, mosse, strumenti... | [9](09-your-content.md) |
| `world`, `encounters` | mappe e selvatici | [10](10-world.md) |
| `time_of_day`, `clock`, `defeat` | ora del giorno, orologio, sconfitta | [10](10-world.md) |
| `shops`, `center` | negozi, cure, PC | [11](11-places-and-people.md) |
| `trainer_encounters`, `interactions` | allenatori, persone, oggetti a terra | [11](11-places-and-people.md) |
| `story`, `quests`, `events`, `descriptive_events` | la storia | [11](11-places-and-people.md) |
| `exploration` | «ho premuto su»: fa tutto lui | [12](12-game-loop.md) |

## Errori

| Eccezione | Quando |
|---|---|
| `DataError` | dati mancanti o sbagliati, id sconosciuto |
| `SaveError` | salvataggio illeggibile o non scrivibile |
| `WorldError` | hai chiesto una cosa impossibile (curare fuori da un Centro) |

Quasi ogni azione che può fallire ha una domanda da fare prima (`can_enter`, `can_use`, `can_buy`...): usala per accendere e spegnere le voci dei menu.

## Se ti perdi

In `examples/` c'è un piccolo programma eseguibile per ogni funzione, e in `game_template/` un gioco completo da cui copiare.

Avanti: [2. Eventi](02-events.md)
