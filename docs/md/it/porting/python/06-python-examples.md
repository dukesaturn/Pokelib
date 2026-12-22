# Python: esempi e test

[English](../../../en/porting/python/06-python-examples.md) · [Python](01-python.md) · [Indice](../../00-index.md)

## Esempi

`porting/Python/examples/` ha **uno script per ogni servizio**, in parallelo con `examples/` della libreria C++. Ognuno gira da solo e stampa ciò che fa:

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

Caricano tutti il mondo di esempio (`tests/data`: mappe, allenatori, un negozio, una lega) con `example_world.create_game()`, quindi l'output è lo stesso a ogni esecuzione: i semi sono fissi.

| Script | Servizio | Cosa mostra |
|---|---|---|
| `data_repository_example.py` | `data` | tipi, nature, curve di crescita, specie e mosse; dati non validi (passa una cartella come argomento) |
| `random_example.py` | `random` | generatori con seme e sequenze ripetibili |
| `localization_example.py` | `localization` | lingue, testi con segnaposto |
| `pokemon_factory_example.py` | `pokemon_factory` | specie e livello, `PokemonSpec`, ripristino di uno stato salvato |
| `item_service_example.py` | `item_service`, `Bag` | pozione, antidoto, una pietra evolutiva e una caramella rara usati dallo zaino |
| `trainer_factory_example.py` | `trainer_factory` | il giocatore e un NPC dai dati |
| `battle_engine_example.py` | `battle_engine` | una lotta intera con un controller e un osservatore |
| `battle_mechanics_example.py` | `battle_engine` | Trasformazione e cronologia della lotta letta dal controller |
| `battle_session_example.py` | `battle_sessions` | interrogare una lotta fotogramma per fotogramma |
| `status_effects_example.py` | `status_effects`, `events` | sostituire il comportamento della scottatura; un osservatore di eventi |
| `save_service_example.py` | `save_service` | salvare e caricare un giocatore, il riepilogo di un salvataggio, un file corrotto |
| `save_slots_example.py` | `save_slots` | slot con nome, elenco, eliminazione |
| `world_service_example.py` | `world` | camminare, edifici, mosse da campo, volo |
| `time_of_day_example.py` | `time_of_day` | le fasce del giorno |
| `clock_example.py` | `clock` | far avanzare l'orologio di gioco |
| `encounter_service_example.py` | `encounters` | tabelle degli incontri e tiri |
| `encounter_modifiers_example.py` | `encounters` | incontri per passo, con e senza repellente; pesca |
| `shop_service_example.py` | `shops` | comprare, vendere e i risultati di errore |
| `center_service_example.py` | `center` | cura e PC |
| `story_service_example.py` | `story` | flag e condizioni |
| `quest_example.py` | `quests` | avviare, far avanzare e completare le missioni |
| `interaction_example.py` | `interactions` | parlare e raccogliere oggetti |
| `trainer_encounter_example.py` | `trainer_encounters` | essere notati e sfidare un allenatore |
| `event_service_example.py` | `events` | aggiungere e sostituire eventi, lanciarli |
| `descriptive_event_example.py` | `descriptive_events` | una scena che ne concatena un'altra |
| `defeat_example.py` | `defeat` | cosa succede quando il giocatore perde |
| `game_state_example.py` | `GameState` | tempo di gioco, impostazioni, orologio di gioco e uno stato salvato |
| `trade_example.py` | `pokemon_trade` | uno scambio con evoluzione, ed evoluzioni per amicizia |
| `breeding_example.py` | `breeding` | la pensione, le uova, la schiusa |
| `collection_example.py` | `Bag`, `item_service` | oggetti per statistiche e PP, mosse ripetibili, un Pokémon cromatico |
| `exploration_example.py` | `exploration` | le chiamate del ciclo di gioco: step, view, confirm |
| `standard_rules_example.py` | `events`, `evolutions`, `obedience`, `center`, `pokedex` | sostituire gli eventi standard e osservarli |

`console.py` contiene i controller e l'osservatore che gli esempi di lotta condividono; `example_world.py` è l'aiuto che punta il contesto a `tests/data`.

## Test

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

lancia `python -m unittest discover` su `porting/Python/tests/`:

| File | Cosa verifica |
|---|---|
| `test_bindings.py` | ogni esempio gira, durata degli oggetti, viste della squadra, viste di lotta scadute, callback che sollevano eccezioni, un'IA Python, forme di lotta, stato di trasformazione |
| `test_flow.py` | `Status` come valore, uno `StatusEffect` personalizzato, contenuto degli eventi e osservatori, esplorazione, sessioni di lotta (con le lotte integrate, con una lotta Python, una lotta che fallisce, una sessione abbandonata), regali, evoluzioni, amicizia, Pokédex, obbedienza, PC, missioni, negozi, salvataggi, configurazione |
| `test_docs.py` | ogni blocco di codice della [guida e reference Python](00-index.md) è Python valido, in inglese e in italiano |

Quando aggiungi un binding, aggiungi l'esempio (un servizio nuovo ne ha sempre uno), un test e la riga nelle pagine API (lancia `python3 scripts/build_python_stubs.py`, poi `python3 scripts/build_python_api.py`).
