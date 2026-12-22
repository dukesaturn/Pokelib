# 8. Salvare e caricare

[English version](../../en/guide/08-saving.md) · [Indice](../00-index.md)

## In breve

| Voglio... | Uso |
|---|---|
| salvare | `saveService().saveGame(state, file)` |
| caricare | `saveService().loadState(file)` |
| più slot | `saveSlots("saves")->list()` |
| dati tuoi | `state.setSetting("chiave", "valore")` |

- **Eventi che partono:** `game_saved`, `game_loaded`
- **Puoi cambiare:** dove scrivere, con `serialize`; il formato no
- **Tutti i dettagli:** [salvataggi](../reference/01-context-data.md)

## Una riga per salvare, una per caricare

```cpp
game->saveService().save(state, "salvataggio.json");
pokelib::GameState ripresa = game->saveService().loadState("salvataggio.json");
```

Si salva tutto: squadra, PC, zaino, soldi, medaglie, Pokédex, pensione, posizione, cespugli tagliati, flag di storia, quest, tempo di gioco, orologio e impostazioni. Gli NPC non servono: si ricostruiscono dai dati. **La lotta in corso non si salva**: salva prima o dopo.

La scrittura è atomica: se salta la corrente, il vecchio file resta intero.

Se vuoi reagire al salvataggio (un messaggio, un suono) usa `saveGame`: scrive lo stesso file ed esegue l'evento `game_saved`.

```cpp
game->saveService().saveGame(state, "salvataggio.json");
```

`save` e gli slot non eseguono l'evento. Caricando parte sempre `game_loaded`.

## Più slot

Per il classico menu «Continua / Nuova partita»:

```cpp
auto slot = game->saveSlots("salvataggi");
slot->save("uno", state);

for (const pokelib::SaveSlotInfo& info : slot->list()) {   // dal più recente
    if (!info.valid)
        continue;   // info.error dice perché
    std::cout << info.slot << ": " << info.summary.playerName << ", medaglie "
              << info.summary.badges << '\n';
}

pokelib::GameState caricata = slot->load("uno");
slot->remove("uno");
```

`list()` non carica le partite: legge solo il riassunto (nome, soldi, medaglie, squadra, catturati, tempo, mappa). I nomi degli slot sono di 1-32 lettere, cifre, `_` o `-`.

## Le tue impostazioni

`GameState` ha un piccolo dizionario per ciò che vuoi ricordare:

```cpp
state.setSetting("velocita_testo", "alta");
state.setting("velocita_testo", "normale");   // "normale" se non esiste
```

## Quando qualcosa va storto

```cpp
try {
    auto partita = game->saveService().loadState("salvataggio.json");
} catch (const pokelib::SaveError& errore) {
    std::cerr << errore.what() << '\n';   // dice quale campo è sbagliato
}
```

Il file viene controllato per intero: un salvataggio manomesso o con contenuti che non esistono più viene rifiutato, non caricato a metà. Attenzione se **togli** specie, mosse o strumenti dai dati dopo aver pubblicato il gioco.

I salvataggi delle versioni precedenti del formato (da 1 a 5) si leggono ancora.

## Senza file

Per il cloud o una console con le sue API, lavora con le stringhe:

```cpp
const std::string testo = game->saveService().serialize(state);
auto ripresa = game->saveService().deserializeState(testo);
```

Esempi: `save_service_example`, `save_slots_example`, `game_state_example`.

Avanti: [9. I tuoi contenuti](09-your-content.md)
