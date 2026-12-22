# 3. Kampf

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Kämpfe](../guide/06-battles.md). Die Objekte `Battle` und `BattleAction` stehen in den [Modellen](06-models.md#kampf).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [BattleEngine: `battle_engine`](#battleengine-battle_engine) | Führt einen ganzen Kampf aus |
| [StatusRegistry: `status_effects`](#statusregistry-status_effects) | Registriert die Statusveränderungen |
| [StatusEffect](#statuseffect) | Das Verhalten eines Status |
| [BattleController](#battlecontroller) | Die Entscheidungen des Spielers im Kampf (schreibst du selbst) |
| [BattleObserver](#battleobserver) | Empfängt, was im Kampf geschieht (schreibst du selbst) |
| [BattleAI](#battleai) | Die Entscheidungen des Gegners |
| [BattleAIRegistry: `battle_ais`](#battleairegistry-battle_ais) | Registriert die KIs |
| [BattleSessionService: `battle_sessions`](#battlesessionservice-battle_sessions) | Kämpfe in einer Schleife mit Einzelbildern |

## BattleEngine: `battle_engine`

`run(setup, controller, observer)` führt den ganzen Kampf aus und gibt das Ergebnis zurück: `Won`, `Lost`, `Caught`, `Escaped`. Den Observer kannst du weglassen.

### Methoden

| `BattleSetup` | Tut |
|---|---|
| `against_wild(player, pokemon)` | Kampf gegen Wilde, auch mit einem Vektor |
| `against_trainer(player, npc)` | Kampf gegen einen Trainer |
| `.with_active_per_side(n)` | Doppel-, Dreierkämpfe... |
| `.with_weather(id)`, `.with_terrain(id)` | Wetter oder Feld zu Beginn |

### Beispiel

```python
automatic = game.battle_ais.create_controller("smart")
setup = pokelib.BattleSetup.against_wild(
    player,
    game.pokemon_factory.create("zubat", 10),
    active_per_side=1,
    weather="rain",
)

outcome = game.battle_engine.run(setup, automatic)
```

`run` führt die Events am Kampfende nicht aus. Rufe nach einem Kampf gegen Wilde `exploration.finish_wild` auf. Rufe nach einer Niederlage `defeat.resolve` auf. Für Trainer auf der Karte benutze `trainer_encounters.challenge`, das sich auch um den Sieg kümmert.

### Was du damit tun kannst

Arenen, Übungskämpfe, Simulationen KI gegen KI, Doppelkämpfe bei Regen.

### Ersetzen

Die Engine nicht. Du änderst sie mit `config/battle.json` (Zahlen, Wetter, Felder), mit Attacken, Fähigkeiten und Items in JSON und mit den KIs.

### Von der Bibliothek benutzt in

Trainer auf der Karte und Kampfsitzungen.

## StatusRegistry: `status_effects`

Sie hält das Verhalten jeder Statusveränderung. Die sechs Standardklassen sind schon registriert. Die Erklärung, die Tabellen und die Beispiele stehen in [Kämpfe: Statusveränderungen](../guide/06-battles.md#statusveränderungen).

### Methoden

| Methode | Tut |
|---|---|
| `add(effekt)` | registriert ein Verhalten; `ValueError`, wenn die Id schon registriert oder nicht deklariert ist |
| `replace(effekt)` | registriert oder ersetzt |
| `has(id)` | gibt es ein Verhalten für diese Id? |
| `effect(status)` | das Verhalten eines Status (eines, das nichts tut, wenn es fehlt) |
| `missing()` | die deklarierten Status ohne Verhalten |

### Ersetzen

`replace`. Neue Status deklarierst du in `custom_statuses` von `battle.json`.

### Von der Bibliothek benutzt in

Der Kampf-Engine, der Schadensberechnung, den heilenden Items und dem Speichern (um die Ids zu erkennen).

## StatusEffect

Das Verhalten **eines** Status. **Du schreibst es selbst**, wenn du einen neuen oder anderen Status willst, und registrierst es dann in `status_effects`.

Nur `id` ist Pflicht: Jede andere Methode hat ein Standardverhalten, das nichts verändert.

### Methoden

| Methode | Entscheidet |
|---|---|
| `id` | auf welchen Status es sich bezieht |
| `initial_counter` | den Anfangszähler (zum Beispiel die Schlafrunden) |
| `phase` | ob es vor oder nach dem Zurückschrecken wirkt |
| `before_action` | ob das Pokémon handelt und ob es geheilt wird |
| `residual_damage` | den Schaden am Rundenende |
| `modify_speed`, `physical_attack_multiplier` | die Modifikatoren der Werte |
| `catch_bonus` | wie sehr er beim Fangen hilft |
| `cured_by(heilung)` | ob eine bestimmte Heilung ihn entfernt |

Die vollständigen Beispiele stehen in [Kämpfe: Statusveränderungen](../guide/06-battles.md#statusveränderungen).

## BattleController

Entscheidet, was der Spieler tut. **Du schreibst ihn selbst.**

### Methoden

| Methode | Wann |
|---|---|
| `choose_action(battle)` | in jeder Runde, einmal pro aktivem Platz (`battle.acting_slot`) |
| `choose_switch(battle)` | wenn du ein anderes Pokémon schicken musst |

Wenn die Aktion nicht gültig ist, wird sie erneut angefordert. Nach 8 falschen Versuchen in Folge löst die Engine einen Fehler aus.

### Was du damit tun kannst

Menüs, Befehle übers Netzwerk, Replays, automatischer Spieler in Tests.

### Ersetzen

Dafür ist er gemacht. `create_ai_controller(ki)` macht aus einer KI einen Controller.

## BattleObserver

`on_event(event)` empfängt alles, was geschieht. **Du schreibst ihn selbst.**

### Beispiel

```python
class Sounds(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("BAM")
```

### Was du damit tun kannst

Text, Animationen, Sounds, Logs, Statistiken. Die Liste der Schlüssel steht in den [Kampf-Events](07-events.md#kampf-events).

## BattleAI

Entscheidet für den Gegner.

### Methoden

| Methode | Tut |
|---|---|
| `choose_action(battle, seite, platz)` | die Attacke |
| `choose_switch(battle, seite)` | den Ersatz |

Enthalten sind `random`, `greedy` und `smart`.

## BattleAIRegistry: `battle_ais`

### Methoden

| Methode | Tut |
|---|---|
| `add(id, factory)` | registriert und **ersetzt**, wenn die Id existiert |
| `has(id)`, `ids` | um zu wissen, was es gibt |
| `create(id)` | eine neue KI |

### Ersetzen

**Eine KI ersetzen:** Schreibe die Klasse und registriere sie. Ein Trainer benutzt sie mit `"ai": "erste_attacke"` in seinem JSON. Wenn du `"smart"` registrierst, änderst du die KI aller, die sie benutzen.

```python
class ErsteAttackeKi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        moves = battle.active(side, slot).moves

        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)

        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)
```

```python
game.battle_ais.add("erste_attacke", ErsteAttackeKi)
```

Registriere sie gleich nach `create_game_context()`.

## BattleSessionService: `battle_sessions`

Er dient dazu, wenn dein Spiel eine Schleife mit Einzelbildern hat und nicht in `run` stehen bleiben darf.

### Methoden

| Methode | Tut |
|---|---|
| `wild(player, pokemon)` | Kampf gegen Wilde, mit den Events am Kampfende |
| `trainer(player, id)` | Trainer auf der Karte, mit `victory` |
| `start(player, gegner, fight)` | ein Kampf, den du selbst baust |
| `menu(battle, platz, erzwungen)` | die zulässigen Entscheidungen, nützlich auch in deinem Controller |

Die `BattleSession` hat zwei Methoden: `poll()` und `answer(aktion)`. `poll` gibt `BattleStep` (einen Satz und eine zu animierende Änderung), `BattlePrompt` (du bist dran) oder `BattleFinished` zurück.

### Beispiel

```python
session = game.battle_sessions.wild(player, [game.pokemon_factory.create("pidgey", 4)])
over = False

while not over:
    update = session.poll()

    if update is None:
        continue

    if isinstance(update, pokelib.BattleStep):
        print(update.message)

    if isinstance(update, pokelib.BattlePrompt):
        session.answer(pokelib.BattleAction.run())

    over = isinstance(update, pokelib.BattleFinished)
```

Der Kampf läuft auf einem anderen Thread. Auch deine Events, die während des Kampfes ausgeführt werden, laufen dort. Solange die Sitzung offen ist, ändere den Spieler nicht von deinem Thread aus, außer um zu antworten. Die Sitzung zu zerstören bricht den Kampf ab.

### Ersetzen

Mit `start` übergibst du deine eigene Kampffunktion, zum Beispiel um das Wetter hinzuzufügen:

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.
