# Documentazione di Pokélib

[English version](../en/00-index.md)

Pokélib è il motore di regole di un gioco Pokémon. Sa come si calcola il danno, quando un Pokémon si evolve, cosa succede se cammini nell'erba alta o perdi una lotta. **Non disegna niente e non legge la tastiera**: quello è il tuo gioco.

Il patto è sempre lo stesso:

```mermaid
flowchart LR
    giocatore["Il giocatore preme un tasto"] --> gioco["Il tuo gioco"]
    gioco -- "chiede" --> lib["Pokélib"]
    lib -- "risponde con dati" --> gioco
    gioco --> schermo["Disegni, suoni, menu"]
```

## La guida

I capitoli seguono l'ordine in cui un gioco prende forma. Puoi leggerli di fila oppure saltare a quello che ti serve.

| # | Capitolo | Leggilo quando vuoi... |
|---|---|---|
| 0 | [Come ragiona la libreria](guide/00-concepts.md) | capire contesto, dati, modelli, servizi, eventi e `GameState` |
| 1 | [Primi passi](guide/01-first-steps.md) | collegare la libreria e capire come si usa |
| 2 | [Eventi: le regole del gioco](guide/02-events.md) | cambiare cosa succede, senza toccare la libreria |
| 3 | [Pokémon](guide/03-pokemon.md) | creare Pokémon, farli crescere ed evolvere |
| 4 | [Allenatori, PC, Pokédex, scambi e uova](guide/04-trainers.md) | dare Pokémon a qualcuno |
| 5 | [Strumenti e zaino](guide/05-items.md) | pozioni, ball, MT, strumenti tenuti |
| 6 | [Lotte](guide/06-battles.md) | far combattere |
| 7 | [Testo, lingue e casualità](guide/07-text-and-random.md) | scrivere a schermo nella lingua giusta |
| 8 | [Salvare e caricare](guide/08-saving.md) | non perdere i progressi |
| 9 | [I tuoi contenuti](guide/09-your-content.md) | inventare specie, mosse, mappe e tutto il resto |
| 10 | [Il mondo](guide/10-world.md) | camminare, entrare nelle case, trovare selvatici |
| 11 | [Persone, posti e storia](guide/11-places-and-people.md) | negozi, Centri, allenatori, quest, scene |
| 12 | [Il ciclo di gioco](guide/12-game-loop.md) | mettere tutto insieme |
| 13 | [L'editor dei dati](guide/13-data-editor.md) | creare contenuti senza scrivere JSON |

Ogni capitolo inizia con **In breve**: le chiamate che ti servono, gli eventi che partono e cosa puoi cambiare. Se hai fretta leggi lo 0, il 2 e il 12.

## Reference

La [reference](reference/00-index.md) elenca servizi, modelli ed eventi: cosa fanno, cosa puoi farci e cosa puoi sostituire.

## «Voglio...»

| Voglio... | Vai a |
|---|---|
| reagire quando succede qualcosa | [eventi](guide/02-events.md) |
| capire perché un evento non parte | [elenco](guide/02-events.md#perché-il-mio-evento-non-parte) |
| far scegliere lo starter | [eventi](guide/11-places-and-people.md#eventi) |
| un capopalestra che dà una medaglia | [allenatori sulla mappa](guide/11-places-and-people.md#allenatori-sulla-mappa) |
| una strada bloccata finché non succede qualcosa | [flag di storia](guide/11-places-and-people.md#flag-di-storia) |
| lotte in doppio | [più Pokémon per lato](guide/06-battles.md#lotte-in-doppio-e-oltre) |
| lotte dentro un gioco a fotogrammi | [sessioni di lotta](guide/06-battles.md#lotte-in-un-gioco-a-fotogrammi) |
| una squadra iniziale diversa | [nuova partita](guide/12-game-loop.md#la-nuova-partita) |
| cambiare cosa succede quando si perde | [eventi](guide/02-events.md#il-tuo-primo-evento) |
| un'IA tutta mia | [IA](guide/06-battles.md#lavversario-lia) |

## Altro

- Usare Pokélib da Python: [panoramica](porting/python/01-python.md), [guida e reference](porting/python/00-index.md), API ([servizi](porting/python/03-python-api-services.md), [modelli](porting/python/04-python-api-model.md), [dati ed enum](porting/python/05-python-api-data.md)), [esempi e test](porting/python/06-python-examples.md)
- Per chi modifica la libreria stessa: [architettura](01-architecture.md), [core](core/00-index.md)
