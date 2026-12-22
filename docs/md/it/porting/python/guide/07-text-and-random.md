# 7. Testo, lingue e casualità

[English version](../../../../en/porting/python/guide/07-text-and-random.md) · [Indice](../00-index.md)

## In breve

| Voglio... | Uso |
|---|---|
| un testo tradotto | `localization.text("move.ember")` |
| cambiare lingua | `localization.set_language("it")` |
| tirare un dado | `random.next_int(1, 6)` |

- **Eventi che partono:** nessuno
- **Puoi cambiare:** testi in `locales/*.json`; il seme con `random_seed`
- **Tutti i dettagli:** [testi e casualità](../reference/01-context-data.md)

## Entrano id, esce testo

Nel codice non ci sono frasi per il giocatore. Gli oggetti ti danno id (`charmander`, `ember`), e la localizzazione li traduce.

```python
loc = game.localization

loc.text("species." + pokemon.species.id)
loc.text("move.thunderbolt")
loc.text("message.item.hp_restored", pokemon="Pikachu", amount="20")

loc.language = "en"    # cambi quando vuoi
```

Per il menu delle lingue: `loc.languages()` e `loc.language_name("it")`.

## Le chiavi

| Cosa | Chiave |
|---|---|
| specie, mossa, strumento | `species.<id>`, `move.<id>`, `item.<id>` |
| descrizione della specie, gruppo uova | `species_description.<id>`, `egg_group.<id>` |
| abilità | `ability.<id>`, `ability_description.<id>` |
| tipo, natura, statistica, stato, sesso | `type.<id>`, `nature.<id>`, `stat.<id>`, `status.<id>`, `gender.<id>` |
| tasche dello zaino | `category.<id>` |
| mappe, edifici, tile | `map.name.<id>`, `building.name.<id>`, `building_kind.<tipo>`, `tile.<id>` |
| ora del giorno, meteo, campo | `time_of_day.<id>`, `weather.<id>`, `terrain.<id>` |
| allenatori | `trainer.name.<id>`, `trainer_class.<classe>` |
| quest | `quest.name.<id>`, `quest.description.<id>`, `quest.objective.<id>.<traguardo>` |
| negozi | `shop.name.<id>` |

Puoi aggiungere **le tue chiavi** (menu, dialoghi) negli stessi file e leggerle con `text`.

Se una chiave manca nella lingua scelta si usa l'inglese; se manca anche lì, vedi la chiave a schermo. Nessun crash, e l'errore salta all'occhio.

## Casualità

Tutto il caso passa da un solo servizio. Usalo anche per le tue cose:

```python
caso = game.random
caso.next_int(1, 6)  # estremi compresi
caso.chance(25)  # vero una volta su quattro
caso.next_double()  # tra 0 e 1
```

Con lo stesso `random_seed` e le stesse scelte, la partita si ripete identica: prezioso per test, replay e per riprodurre un bug.

Esempi: `localization_example`, `random_example`.

Avanti: [8. Salvare](08-saving.md)
