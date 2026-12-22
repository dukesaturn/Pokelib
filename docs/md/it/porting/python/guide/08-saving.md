# 8. Salvare e caricare

[English version](../../../../en/porting/python/guide/08-saving.md) · [Indice](../00-index.md)

## In breve

| Voglio... | Uso |
|---|---|
| salvare | `save_service.save_game(state, file)` |
| caricare | `save_service.load_state(file)` |
| più slot | `save_slots("saves").list()` |
| dati tuoi | `state.set_setting("chiave", "valore")` |

- **Eventi che partono:** `game_saved`, `game_loaded`
- **Puoi cambiare:** dove scrivere, con `serialize`; il formato no
- **Tutti i dettagli:** [salvataggi](../reference/01-context-data.md)

## Una riga per salvare, una per caricare

```python
game.save_service.save(state, "salvataggio.json")
ripresa = game.save_service.load_state("salvataggio.json")
```

Si salva tutto: squadra, PC, zaino, soldi, medaglie, Pokédex, pensione, posizione, cespugli tagliati, flag di storia, quest, tempo di gioco, orologio e impostazioni. Gli NPC non servono: si ricostruiscono dai dati. **La lotta in corso non si salva**: salva prima o dopo.

La scrittura è atomica: se salta la corrente, il vecchio file resta intero.

Se vuoi reagire al salvataggio (un messaggio, un suono) usa `save_game`: scrive lo stesso file ed esegue l'evento `game_saved`.

```python
game.save_service.save_game(state, "salvataggio.json")
```

`save` e gli slot non eseguono l'evento. Caricando parte sempre `game_loaded`.

## Più slot

Per il classico menu «Continua / Nuova partita»:

```python
slot = game.save_slots("salvataggi")
slot.save("uno", state)

for info in slot.list():  # dal più recente
    if not info.valid:
        continue  # info.error dice perché
    print(f"{info.slot}: {info.summary.player_name}, medaglie {info.summary.badges}")

caricata = slot.load("uno")
slot.remove("uno")
```

`list()` non carica le partite: legge solo il riassunto (nome, soldi, medaglie, squadra, catturati, tempo, mappa). I nomi degli slot sono di 1-32 lettere, cifre, `_` o `-`.

## Le tue impostazioni

`GameState` ha un piccolo dizionario per ciò che vuoi ricordare:

```python
state.set_setting("velocita_testo", "alta")
state.setting("velocita_testo", "normale")  # "normale" se non esiste
```

## Quando qualcosa va storto

```python
try:
    partita = game.save_service.load_state("save.json")
except pokelib.SaveError as error:
    print(error)    # dice quale campo è sbagliato
```

Il file viene controllato per intero: un salvataggio manomesso o con contenuti che non esistono più viene rifiutato, non caricato a metà. Attenzione se **togli** specie, mosse o strumenti dai dati dopo aver pubblicato il gioco.

I salvataggi delle versioni precedenti del formato (da 1 a 5) si leggono ancora.

## Senza file

Per il cloud o una console con le sue API, lavora con le stringhe:

```python
testo = game.save_service.serialize(state)
ripresa = game.save_service.deserialize_state(testo)
```

Esempi: `save_service_example`, `save_slots_example`, `game_state_example`.

Avanti: [9. I tuoi contenuti](09-your-content.md)
