# 7. Text, Sprachen und Zufall

[Italiano](../../../../it/porting/python/guide/07-text-and-random.md) · [English](../../../../en/porting/python/guide/07-text-and-random.md) · [Français](../../../../fr/porting/python/guide/07-text-and-random.md) · [Español](../../../../es/porting/python/guide/07-text-and-random.md) · [Index](../00-index.md)

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| einen übersetzten Text | `localization.text("move.ember")` |
| die Sprache wechseln | `localization.set_language("de")` |
| würfeln | `random.next_int(1, 6)` |

- **Events, die ausgelöst werden:** keine
- **Das kannst du ändern:** Texte in `locales/*.json`; den Seed mit `random_seed`
- **Alle Details:** [Texte und Zufall](../reference/01-context-data.md)

## Ids hinein, Text heraus

Im Code stehen keine Sätze für den Spieler. Die Objekte geben dir Ids (`charmander`, `ember`), und die Lokalisierung übersetzt sie.

```python
loc = game.localization

loc.text("species." + pokemon.species.id)
loc.text("move.thunderbolt")
loc.text("message.item.hp_restored", pokemon="Pikachu", amount="20")

loc.language = "en"    # wechsle, wann du willst
```

Für das Sprachmenü: `loc.languages()` und `loc.language_name("de")`.

## Die Schlüssel

| Was | Schlüssel |
|---|---|
| Art, Attacke, Item | `species.<id>`, `move.<id>`, `item.<id>` |
| Beschreibung der Art, Eigruppe | `species_description.<id>`, `egg_group.<id>` |
| Fähigkeit | `ability.<id>`, `ability_description.<id>` |
| Typ, Wesen, Wert, Status, Geschlecht | `type.<id>`, `nature.<id>`, `stat.<id>`, `status.<id>`, `gender.<id>` |
| Taschen des Beutels | `category.<id>` |
| Karten, Gebäude, Tiles | `map.name.<id>`, `building.name.<id>`, `building_kind.<art>`, `tile.<id>` |
| Tageszeit, Wetter, Feld | `time_of_day.<id>`, `weather.<id>`, `terrain.<id>` |
| Trainer | `trainer.name.<id>`, `trainer_class.<klasse>` |
| Quests | `quest.name.<id>`, `quest.description.<id>`, `quest.objective.<id>.<ziel>` |
| Läden | `shop.name.<id>` |

Du kannst **deine eigenen Schlüssel** (Menüs, Dialoge) in dieselben Dateien einfügen und mit `text` lesen.

Fehlt ein Schlüssel in der gewählten Sprache, wird Englisch benutzt; fehlt er auch dort, siehst du den Schlüssel auf dem Bildschirm. Kein Absturz, und der Fehler fällt auf.

## Zufall

Aller Zufall läuft über einen einzigen Service. Benutze ihn auch für deine eigenen Dinge:

```python
zufall = game.random
zufall.next_int(1, 6)  # Grenzen eingeschlossen
zufall.chance(25)  # wahr in einem von vier Fällen
zufall.next_double()  # zwischen 0 und 1
```

Mit demselben `random_seed` und denselben Entscheidungen wiederholt sich das Spiel identisch: wertvoll für Tests, Replays und um einen Bug zu reproduzieren.

Beispiele: `localization_example`, `random_example`.

Weiter: [8. Speichern](08-saving.md)
