# 1. Contesto, dati, testi e salvataggi

[← Reference](00-index.md)

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [GameContext](#gamecontext) | La porta d'ingresso a tutti i servizi |
| [DataRepository: `data`](#datarepository-data) | Legge ciò che sta nei JSON |
| [LocalizationService: `localization`](#localizationservice-localization) | Testi tradotti e lingue |
| [Random: `random`](#random-random) | I numeri casuali della partita |
| [SaveService: `save_service`](#saveservice-save_service) | Salva e ricarica la partita |
| [SaveSlotService: `save_slots(cartella)`](#saveslotservice-save_slotscartella) | Più salvataggi in una cartella |

## GameContext

È la porta d'ingresso. Lo crei con `create_game_context()` e gli chiedi i servizi. Deve vivere più a lungo di tutto ciò che hai ottenuto da lui.

### Metodi

| Metodo | Restituisce |
|---|---|
| `new_game(id, nome)` | un `GameState` nuovo, dopo l'evento `new_game` |
| `save_slots(cartella)` | un nuovo `SaveSlotService`, tuo |
| tutti gli altri | un riferimento al servizio |

### Sostituire

No. L'interfaccia è pubblica, ma la libreria usa sempre il suo contesto.

## DataRepository: `data`

Legge tutto ciò che sta nei JSON.

### Metodi

| Contenuto | Elenco | Cerca (può non trovare) | Prendi (errore se manca) |
|---|---|---|---|
| nature | `natures()` | `find_nature` | `nature` |
| curve di crescita | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| mosse | `all_moves` | `find_move` | `move` |
| abilità | `all_abilities()` | `find_ability` | `ability` |
| strumenti | `all_items()` | `find_item` | `item` |
| specie | `all_species()` | `find_species`, `find_species_by_dex` | `species` |
| allenatori | `all_trainers()` | `find_trainer` | `trainer` |
| edifici | `all_buildings()` | `find_building` | `building` |
| mappe | `all_maps()` | `find_map` | `map` |
| quest | `all_quests()` | `find_quest` | `quest` |
| negozi | `all_shops()` | `find_shop` | `shop` |

Poi ci sono `types`, `new_game_config()`, `world_config()`, `game_config()`, `battle_config()` e `is_known_flag(flag)`.

### Esempio

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### Cosa puoi farci

- Un Pokédex completo con statistiche e mosse.
- Una schermata che spiega uno strumento o una mossa.
- Sapere in quali mappe vive una specie, da `species.encounters`.
- Una tabella dei tipi.

### Sostituire

No. Cambi i dati con `data_override_directory`. I formati sono nel capitolo [I tuoi contenuti](../guide/09-your-content.md). Un JSON sbagliato lancia `DataError` all'avvio.

### Usato dalla libreria da

Quasi tutti i servizi.

## LocalizationService: `localization`

### Metodi

| Metodo | Fa |
|---|---|
| `text(chiave, parametri)` | il testo tradotto, con `{nome}` sostituiti |
| `has(chiave)` | dice se la chiave esiste |
| `language()`, `default_language` | lingua attuale e di riserva |
| `languages()`, `language_name(id)` | per il menu delle lingue |
| `set_language(id)` | cambia lingua al volo |

Se una chiave manca nella lingua attuale usa l'inglese. Se manca anche lì restituisce la chiave stessa.

### Esempio

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("it")
name = game.localization.text("species.pikachu")
```

### Cosa puoi farci

Menu lingua, testi tuoi nello stesso file di quelli della libreria, nomi di specie e mosse.

### Sostituire

No dentro la libreria. Cambi i testi in `locales/`, anche solo alcuni, o aggiungi una lingua. `describe_battle_event` accetta però qualsiasi `LocalizationService`: lì puoi passare il tuo.

### Usato dalla libreria da

`item_service` (messaggi), `battle_sessions` (frasi e menu).

## Random: `random`

### Metodi

| Metodo | Fa |
|---|---|
| `next_int(min, max)` | un intero, estremi compresi |
| `chance(percentuale)` | vero con quella probabilità |
| `next_double()` | tra 0 e 1 |

### Esempio

```python
if game.random.chance(10):
    "Evento raro!\n"
```

### Cosa puoi farci

Eventi casuali tuoi che rispettano il seme della partita.

### Sostituire

No. Puoi fissare `random_seed` per avere partite ripetibili, utile nei test.

### Usato dalla libreria da

Fabbrica Pokémon, motore di lotta, IA, incontri, pensione, esplorazione.

## SaveService: `save_service`

### Metodi

| Metodo | Fa | Esegue l'evento |
|---|---|---|
| `save(state, file)` | scrive la partita | no |
| `save_game(state, file)` | come sopra | `game_saved` |
| `load_state(file)` | rilegge la partita | `game_loaded` |
| `serialize`, `deserialize_state` | la stessa cosa su una stringa | `game_loaded` in lettura |
| `describe(file)` | un riassunto `SaveSummary` senza caricare | no |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | solo il giocatore, senza orologio e impostazioni | no |

Gli errori sono `SaveError`.

### Esempio

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### Cosa puoi farci

Salvataggio automatico, salvataggio in cloud (con la stringa), anteprima nel menu principale.

### Sostituire

Il formato no. Per scrivere altrove (cloud, database, cifratura) usa `serialize` e `deserialize_state` e gestisci tu il trasporto. Per dati tuoi usa `state.set_setting`.

### Usato dalla libreria da

`save_slots()`.

## SaveSlotService: `save_slots(cartella)`

### Metodi

| Metodo | Fa |
|---|---|
| `list()` | gli slot, dal più recente, anche quelli rovinati (`valid == false`) |
| `save(slot, state)`, `load(slot)` | scrive e legge |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory` | gestione |

Il nome di uno slot ha al massimo 32 caratteri: lettere, cifre, `_` e `-`. Il `save` degli slot **non** esegue `game_saved`. `load` esegue `game_loaded`.

### Esempio

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else " (rovinato)")
```

### Sostituire

Sì, facilmente: è un oggetto tuo, puoi scrivere un'altra implementazione di `SaveSlotService` sopra `serialize`.
