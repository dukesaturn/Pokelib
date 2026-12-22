# 5. Items und Beutel

[Italiano](../../../../it/porting/python/guide/05-items.md) · [English](../../../../en/porting/python/guide/05-items.md) · [Français](../../../../fr/porting/python/guide/05-items.md) · [Español](../../../../es/porting/python/guide/05-items.md) · [Index](../00-index.md)

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| etwas in den Beutel legen | `player.bag.add("potion", 3)` |
| wissen, ob es zu etwas nützt | `item_service.can_use(item, pokemon)` |
| es an einem Teammitglied benutzen | `item_service.use_on_party(player, "potion", 0)` |
| es tragen lassen | `pokemon.set_held_item("leftovers")` |

- **Events, die ausgelöst werden:** `item_used`, und bei Bedarf `level_up` und `evolution`
- **Das kannst du ändern:** neue Items in `items/*.json`
- **Alle Details:** [`item_service`](../reference/02-pokemon-trainers.md)

## Der Beutel

```python
player.bag.add("potion", 3)  # sagt, wie viele wirklich hineingekommen sind
player.bag.remove("potion")  # False, wenn du nicht genug hast
player.bag.count("potion")
player.bag.has("town_map")  # praktisch für Basis-Items
```

Für das Beutelmenü fragst du jeweils **eine Tasche** ab:

```python
for eintrag in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + eintrag.item_id)

    print(f"{name} x{eintrag.quantity}")
```

Die Taschen sind: `Medicine`, `Ball`, `Machine` (TM), `HiddenMachine` (VM), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Ein Item benutzen

```python
items = game.item_service
trank = game.data.item("potion")

if items.can_use(trank, pokemon):
    ergebnis = items.use_from_bag(player.bag, "potion", pokemon)
    for satz in ergebnis.messages:
        print(satz)
```

- `can_use` ändert nichts: Benutze es, um nutzlose Einträge auszugrauen.
- `use_from_bag` verbraucht das Item **nur, wenn es etwas bewirkt hat**.
- Die Meldungen sind schon übersetzt.
- `ergebnis.level_up` und `ergebnis.evolved_into` sagen dir, ob du eine Animation zeigen musst.

Für ein Pokémon des Teams solltest du während des Spiels `use_on_party` bevorzugen: Es tut dasselbe und führt auch die Events aus (`item_used`, `level_up`, `evolution`).

```python
ergebnis = game.item_service.use_on_party(player, "rare_candy", 0)
```

**TMs und VMs nur für die, die es können:** Eine TM oder VM lässt sich an einem Pokémon nur benutzen, wenn seine Art die Attacke in `machines` aufführt (siehe [Deine Inhalte](09-your-content.md#arten)). Prüfe vorher mit `pokemon.can_learn_by_machine("thunderbolt")` oder mit `item_service.can_use`: Es gibt `false` zurück, wenn die Art sie nicht lernen kann, wenn sie sie schon kennt oder wenn kein Platz ist und du keine zu vergessende Attacke gewählt hast.

Manche Items verlangen, dass du eine Attacke wählst (Äther, AP-Plus, eine TM an einem Pokémon mit vier Attacken):

```python
wahl = pokelib.ItemUseContext()
wahl.move_slot = 1  # welche Attacke aufgeladen wird
wahl.replace_move_slot = 3  # welche Attacke vergessen wird
game.item_service.use_from_bag(player.bag, "ether", pokemon, wahl)
```

## Was ein Item bewirken kann

Das bestimmst du in seiner JSON-Datei, ohne Code:

| Wirkung | Beispiel |
|---|---|
| KP zurückgeben | Trank |
| einen Status heilen | Gegengift, Hyperheiler |
| wiederbeleben | Beleber |
| AP zurückgeben | Äther, Elixier |
| ein Level steigen lassen | Sonderbonbon |
| Basispunkte geben | Protein |
| maximale AP erhöhen | AP-Plus |
| entwickeln | Steine |
| eine Attacke lehren | TM (wird verbraucht), VM (bleibt) |
| fangen | die Bälle (nur im Kampf) |

Andere Items dienen anderen Zwecken: die [Angeln und Schutz-Items](10-world.md#angeln-und-schutz-items) und die **getragenen**.

## Getragene Items

```python
pokemon.set_held_item("leftovers")  # Überreste
pokemon.set_held_item("")  # abnehmen
```

Sie wirken im Kampf von selbst: Beeren, die im richtigen Moment gegessen werden, Überreste, Holzkohle, Wahlschal, Leben-Orb, Fokusband, EP-Teiler und so weiter. Ein Item zwischen Beutel und Pokémon zu verschieben ist Aufgabe deines Menüs (`remove` und dann `set_held_item`).

Kaufen und verkaufen: [Läden](11-places-and-people.md#läden).

Beispiel: `item_service_example`.

Weiter: [6. Kämpfe](06-battles.md)
