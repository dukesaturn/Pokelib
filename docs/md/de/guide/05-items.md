# 5. Items und Beutel

[Italiano](../../it/guide/05-items.md) · [English](../../en/guide/05-items.md) · [Français](../../fr/guide/05-items.md) · [Español](../../es/guide/05-items.md) · [Index](../00-index.md)

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| etwas in den Beutel legen | `player.bag().add("potion", 3)` |
| wissen, ob es zu etwas nützt | `itemService().canUse(item, pokemon)` |
| es an einem Teammitglied benutzen | `itemService().useOnParty(player, "potion", 0)` |
| es tragen lassen | `pokemon.setHeldItem("leftovers")` |

- **Events, die ausgelöst werden:** `item_used`, und bei Bedarf `level_up` und `evolution`
- **Das kannst du ändern:** neue Items in `items/*.json`
- **Alle Details:** [`itemService()`](../reference/02-pokemon-trainers.md)

## Der Beutel

```cpp
player.bag().add("potion", 3);   // sagt, wie viele wirklich hineingekommen sind
player.bag().remove("potion");   // false, wenn du nicht genug hast
player.bag().count("potion");
player.bag().has("town_map");   // praktisch für Basis-Items
```

Für das Beutelmenü fragst du jeweils **eine Tasche** ab:

```cpp
for (const auto& eintrag : player.bag().pocket(pokelib::ItemCategory::Medicine))
    std::cout << game->localization().text("item." + eintrag.itemId) << " x" << eintrag.quantity
              << '\n';
```

Die Taschen sind: `Medicine`, `Ball`, `Machine` (TM), `HiddenMachine` (VM), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Ein Item benutzen

```cpp
auto& items = game->itemService();
const pokelib::ItemData& trank = game->data().item("potion");

if (items.canUse(trank, pokemon)) {
    const auto ergebnis = items.useFromBag(player.bag(), "potion", pokemon);
    for (const std::string& satz : ergebnis.messages)
        std::cout << satz << '\n';
}
```

- `canUse` ändert nichts: Benutze es, um nutzlose Einträge auszugrauen.
- `useFromBag` verbraucht das Item **nur, wenn es etwas bewirkt hat**.
- Die Meldungen sind schon übersetzt.
- `ergebnis.levelUp` und `ergebnis.evolvedInto` sagen dir, ob du eine Animation zeigen musst.

Für ein Pokémon des Teams solltest du während des Spiels `useOnParty` bevorzugen: Es tut dasselbe und führt auch die Events aus (`item_used`, `level_up`, `evolution`).

```cpp
const auto ergebnis = game->itemService().useOnParty(player, "rare_candy", 0);
```

**TMs und VMs nur für die, die es können:** Eine TM oder VM lässt sich an einem Pokémon nur benutzen, wenn seine Art die Attacke in `machines` aufführt (siehe [Deine Inhalte](09-your-content.md#arten)). Prüfe vorher mit `pokemon.canLearnByMachine("thunderbolt")` oder mit `itemService().canUse`: Es gibt `false` zurück, wenn die Art sie nicht lernen kann, wenn sie sie schon kennt oder wenn kein Platz ist und du keine zu vergessende Attacke gewählt hast.

Manche Items verlangen, dass du eine Attacke wählst (Äther, AP-Plus, eine TM an einem Pokémon mit vier Attacken):

```cpp
pokelib::ItemUseContext wahl;
wahl.moveSlot = 1;          // welche Attacke aufgeladen wird
wahl.replaceMoveSlot = 3;   // welche Attacke vergessen wird
game->itemService().useFromBag(player.bag(), "ether", pokemon, wahl);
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

```cpp
pokemon.setHeldItem("leftovers");   // Überreste
pokemon.setHeldItem("");            // abnehmen
```

Sie wirken im Kampf von selbst: Beeren, die im richtigen Moment gegessen werden, Überreste, Holzkohle, Wahlschal, Leben-Orb, Fokusband, EP-Teiler und so weiter. Ein Item zwischen Beutel und Pokémon zu verschieben ist Aufgabe deines Menüs (`remove` und dann `setHeldItem`).

Kaufen und verkaufen: [Läden](11-places-and-people.md#läden).

Beispiel: `item_service_example`.

Weiter: [6. Kämpfe](06-battles.md)
