# 12. Die Spielschleife

[Italiano](../../it/guide/12-game-loop.md) · [English](../../en/guide/12-game-loop.md) · [Français](../../fr/guide/12-game-loop.md) · [Español](../../es/guide/12-game-loop.md) · [Index](../00-index.md)

Du hast die Teile gesehen. Jetzt setzen wir sie zusammen. Ein Pokémon-Spiel tut immer dasselbe:

```mermaid
flowchart TD
    input["Eingabe des Spielers"] --> tipo{"Pfeil oder Aktion?"}
    tipo -- Pfeil --> step["exploration().step"]
    tipo -- Aktion --> confirm["exploration().confirm"]
    step --> lotta{"Trainer oder Wilde?"}
    lotta -- ja --> sessione["Kampfsitzung"]
    lotta -- nein --> disegna["exploration().view und zeichnen"]
    confirm --> disegna
    sessione --> disegna
```

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| einen Pfeil | `exploration().step(state, richtung)` |
| die Aktionstaste | `exploration().confirm(state)` |
| was zu zeichnen ist | `exploration().view(player)` |
| anfangen | `newGame("player", "Rot")` |

- **Events, die ausgelöst werden:** die der Welt, des Kampfes und der Orte; `new_game` am Anfang
- **Das kannst du ändern:** jede Regel mit den [Events](02-events.md)
- **Alle Details:** [`exploration()`](../reference/04-world.md)

## Zwei Aufrufe für die Erkundung

Mit `exploration()` musst du Bewegung, Türen, Events, Trainer und Wilde nicht von Hand kombinieren.

**Pfeil gedrückt:**

```cpp
const pokelib::StepResult schritt = game->exploration().step(state, pokelib::Direction::Up);
if (schritt.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "es braucht " + schritt.requiredMove */
}
if (schritt.event)
    game->localization().text(schritt.event->textKey);   // Event schon ausgeführt
if (schritt.trainerId) {
    auto kampf = game->battleSessions().trainer(state.player(), *schritt.trainerId);
} else if (schritt.wildEncounter()) {
    auto kampf = game->battleSessions().wild(state.player(), schritt.wild);
}
```

(Die Sitzung muss aufbewahrt werden, solange der Kampf dauert: Halte sie im Beispiel in einer Variablen deines Spiels.)

`step` betritt die Häuser, wenn du an die Tür kommst, verlässt sie, wenn du vom Eingang nach unten gehst, führt die Events aus, prüft, ob dich jemand gesehen hat, und würfelt die Begegnungen. Für die Trainer startet es den Kampf nicht: Es sagt es dir nur.

**Aktionstaste:**

```cpp
const pokelib::ConfirmResult aktion = game->exploration().confirm(state);

switch (aktion.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(aktion.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // aktion.itemId, aktion.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // Beutel voll: ist im PC gelandet
    // passt nirgends hinein: bleibt am Boden
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(aktion.textKey);
        break;
    default:
        break;   // Tür, oder nichts
}
```

## Ein Aufruf zum Zeichnen

```cpp
const pokelib::WorldView ansicht = game->exploration().view(state.player());
ansicht.tiles;       // Ids der Tiles, Zeile für Zeile: tiles[y * width + x]
ansicht.buildings;   // Position, Größe, Tür, Fassade
ansicht.trainers;    // wer und wohin er schaut (auch talkers und pickups)
ansicht.player;      // wo du bist
ansicht.canEnter;    // und canLeave, canHeal: für die Hinweise auf dem Bildschirm
```

In einem Innenraum ist `ansicht.interior` wahr und `ansicht.roomKind` sagt, welcher Raum es ist. Die Ansicht ist ein Foto: Fordere sie nach jeder Änderung neu an.

## Das neue Spiel

`game->newGame("player", name)` führt das Event `new_game` aus, das `config/newgame.json` liest:

```json
{
  "party": [
    { "species": "charmander", "level": 5 }
  ],
  "bag": { "potion": 5, "poke_ball": 10 },
  "money": 3000,
  "flags": ["has_starter"],
  "map": "dawnbrook",
  "x": 16,
  "y": 12,
  "facing": "down"
}
```

Alles ist optional. Ohne `map` beginnt man an der Startposition der Welt.

## Ein ganzes Spiel, im Kleinen

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rot");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto pilot = createAiController(game->battleAis().create("greedy"));

    for (char taste; std::cin >> taste && taste != 'q';) {
        const Direction dir = taste == 'w'   ? Direction::Up
                              : taste == 's' ? Direction::Down
                              : taste == 'a' ? Direction::Left
                                             : Direction::Right;
        StepResult schritt = game->exploration().step(state, dir);
        std::optional<BattleOutcome> ergebnis;
        if (schritt.trainerId) {
            ergebnis =
                game->trainerEncounters().challenge(state.player(), *schritt.trainerId, *pilot);
        } else if (schritt.wildEncounter()) {
            ergebnis = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), schritt.wild), *pilot);
            game->exploration().finishWild(state.player(), *ergebnis, schritt.wild);
        }
        if (ergebnis)
            game->defeat().resolve(state.player(), *ergebnis);

        game->clock().advance(state, 1);
        const WorldView ansicht = game->exploration().view(state.player());
        std::cout << ansicht.mapId << ' ' << ansicht.player.at.x << ',' << ansicht.player.at.y
                  << '\n';
    }
    game->saveService().save(state, "spielstand.json");
}
```

Ersetze die Tastatur durch deine Eingabe, `pilot` durch deine Menüs und die Ausgabe durch deine Grafik: Die Struktur bleibt dieselbe.

## Die Standardregeln ändern

Wie ein Spiel beginnt, was passiert, wenn du gewinnst oder verlierst: Das sind [Events](02-events.md). Ersetze sie, **bevor** du `newGame` aufrufst.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class StartMitEvoli final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<StartMitEvoli>());
pokelib::GameState spiel = game->newGame("player", "Rot");
```

## Das Beispielspiel

`game_template/` ist ein vollständiges 3D-Spiel auf raylib: `game_template/logic/` benutzt Pokélib und bereitet vor, was gezeigt wird, `game_template/engine/` zeichnet nur. Es ist ein gutes Modell zum Abschreiben.

Beispiele: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Weiter: [13. Der Daten-Editor](13-data-editor.md)
