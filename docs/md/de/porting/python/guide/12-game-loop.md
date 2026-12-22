# 12. Die Spielschleife

[Italiano](../../../../it/porting/python/guide/12-game-loop.md) · [English](../../../../en/porting/python/guide/12-game-loop.md) · [Français](../../../../fr/porting/python/guide/12-game-loop.md) · [Español](../../../../es/porting/python/guide/12-game-loop.md) · [Index](../00-index.md)

Du hast die Teile gesehen. Jetzt setzen wir sie zusammen. Ein Pokémon-Spiel tut immer dasselbe:

```mermaid
flowchart TD
    input["Eingabe des Spielers"] --> tipo{"Pfeil oder Aktion?"}
    tipo -- Pfeil --> step["exploration.step"]
    tipo -- Aktion --> confirm["exploration.confirm"]
    step --> lotta{"Trainer oder Wilde?"}
    lotta -- ja --> sessione["Kampfsitzung"]
    lotta -- nein --> disegna["exploration.view und zeichnen"]
    confirm --> disegna
    sessione --> disegna
```

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| einen Pfeil | `exploration.step(state, richtung)` |
| die Aktionstaste | `exploration.confirm(state)` |
| was zu zeichnen ist | `exploration.view(player)` |
| anfangen | `new_game("player", "Rot")` |

- **Events, die ausgelöst werden:** die der Welt, des Kampfes und der Orte; `new_game` am Anfang
- **Das kannst du ändern:** jede Regel mit den [Events](02-events.md)
- **Alle Details:** [`exploration`](../reference/04-world.md)

## Zwei Aufrufe für die Erkundung

Mit `exploration` musst du Bewegung, Türen, Events, Trainer und Wilde nicht von Hand kombinieren.

**Pfeil gedrückt:**

```python
step = game.exploration.step(state, pokelib.Direction.UP)

if step.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "es braucht " + schritt.requiredMove

if step.event:
    game.localization.text(step.event.text_key)    # Event schon ausgeführt

if step.trainer_id:
    kampf = game.battle_sessions.trainer(state.player, step.trainer_id)
elif step.wild_encounter:
    kampf = game.battle_sessions.wild(state.player, step.wild)
```

(Die Sitzung muss aufbewahrt werden, solange der Kampf dauert: Halte sie im Beispiel in einer Variablen deines Spiels.)

`step` betritt die Häuser, wenn du an die Tür kommst, verlässt sie, wenn du vom Eingang nach unten gehst, führt die Events aus, prüft, ob dich jemand gesehen hat, und würfelt die Begegnungen. Für die Trainer startet es den Kampf nicht: Es sagt es dir nur.

**Aktionstaste:**

```python
aktion = game.exploration.confirm(state)

if aktion.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(aktion.text_key)
elif aktion.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # aktion.itemId, aktion.quantity
elif aktion.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # Beutel voll: ist im PC gelandet
elif aktion.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # passt nirgends hinein: bleibt am Boden
elif aktion.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(aktion.text_key)
else:
    ...    # Tür, oder nichts
```

## Ein Aufruf zum Zeichnen

```python
ansicht = game.exploration.view(state.player)
ansicht.tiles  # Ids der Tiles, Zeile für Zeile: tiles[y * width + x]
ansicht.buildings  # Position, Größe, Tür, Fassade
ansicht.trainers  # wer und wohin er schaut (auch talkers und pickups)
ansicht.player  # wo du bist
ansicht.can_enter  # und canLeave, canHeal: für die Hinweise auf dem Bildschirm
```

In einem Innenraum ist `ansicht.interior` wahr und `ansicht.room_kind` sagt, welcher Raum es ist. Die Ansicht ist ein Foto: Fordere sie nach jeder Änderung neu an.

## Das neue Spiel

`game.new_game("player", name)` führt das Event `new_game` aus, das `config/newgame.json` liest:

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

```python
import pokelib

TASTEN = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "Rot")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
pilot = game.battle_ais.create_controller("greedy")

while (taste := input("> ")) != "q":
    step = game.exploration.step(state, TASTEN.get(taste, pokelib.Direction.RIGHT))
    ergebnis = None

    if step.trainer_id:
        ergebnis = game.trainer_encounters.challenge(state.player, step.trainer_id, pilot)
    elif step.wild_encounter:
        setup = game.exploration.wild_battle(state.player, step.wild)
        ergebnis = game.battle_engine.run(setup, pilot)
        game.exploration.finish_wild(state.player, ergebnis, step.wild)

    if ergebnis is not None:
        game.defeat.resolve(state.player, ergebnis)

    game.clock.advance(state, 1)
    view = game.exploration.view(state.player)

    print(view.map_id, view.player.at.x, view.player.at.y)

game.save_service.save(state, "spielstand.json")
```

Ersetze die Tastatur durch deine Eingabe, `pilot` durch deine Menüs und die Ausgabe durch deine Grafik: Die Struktur bleibt dieselbe.

## Die Standardregeln ändern

Wie ein Spiel beginnt, was passiert, wenn du gewinnst oder verlierst: Das sind [Events](02-events.md). Ersetze sie, **bevor** du `new_game` aufrufst.

```python
class StartMitEvoli(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(StartMitEvoli())
spiel = game.new_game("player", "Rot")
```

## Das Beispielspiel

`game_template/` ist ein vollständiges 3D-Spiel auf raylib: `game_template/logic/` benutzt Pokélib und bereitet vor, was gezeigt wird, `game_template/engine/` zeichnet nur. Es ist ein gutes Modell zum Abschreiben.

Beispiele: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Weiter: [13. Der Daten-Editor](13-data-editor.md)
