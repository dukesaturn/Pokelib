# 6. Kämpfe

[Italiano](../../../../it/porting/python/guide/06-battles.md) · [English](../../../../en/porting/python/guide/06-battles.md) · [Français](../../../../fr/porting/python/guide/06-battles.md) · [Español](../../../../es/porting/python/guide/06-battles.md) · [Index](../00-index.md)

Die Kampfschleife ist schon geschrieben. Du beantwortest zwei Fragen: **Was tut der Spieler?** und **Wie zeige ich, was passiert?**

```mermaid
sequenceDiagram
    participant G as Dein Spiel
    participant M as Kampf-Engine
    G->>M: run(setup, controller, observer)
    loop jede Runde
        M->>G: choose_action (controller)
        M->>G: on_event, on_event... (observer)
    end
    M-->>G: Ergebnis: gewonnen, verloren, gefangen, geflohen
```

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| Kampf im Terminal oder Test | `battle_engine.run(setup, controller, observer)` |
| Kampf in einem Spiel mit Einzelbildern | `battle_sessions.wild(player, wilde)` |
| Trainer auf der Karte | `trainer_encounters.challenge(player, id, controller, observer)` |
| einen automatischen Spieler | `battle_ais.create_controller("smart")` |

- **Events, die ausgelöst werden:** `level_up`, `pokemon_fainted`, `move_learn_requested`; am Ende `victory`, `wild_victory`, `caught` oder `fled`
- **Das kannst du ändern:** Controller, Observer und KI mit eigenen Klassen; Zahlen und Wetter in `battle.json`
- **Alle Details:** [Kampf](../reference/03-battle.md)

## Der einfachste Kampf

Die Entscheidungen liegen im **Controller**, die Darstellung im **Observer**:

```python
import pokelib


class ErsteAttacke(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Ausgabe(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Rot")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
ergebnis = game.battle_engine.run(setup, ErsteAttacke(), Ausgabe(game.localization))

# wenn du verloren hast, wendet es die Folgen an
game.defeat.resolve(state.player, ergebnis)
```

Das ist die niedrigste Kontrollebene: `run` führt den Kampf aus, sonst nichts. Rufe nach einem Kampf gegen Wilde `finish_wild` auf, das `wild_victory`, `caught` oder `fled` auslöst (und damit die Entwicklungen):

```python
gegner = [game.pokemon_factory.create("pidgey", 4)]

resultat = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, gegner),
    controller,
    observer,
)

game.exploration.finish_wild(player, resultat, gegner)
game.defeat.resolve(player, resultat)
```

`battle_sessions.wild` macht das schon von selbst.

Gegen einen Trainer ändert sich nur die Vorbereitung:

```python
rivale = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, rivale), controller, observer)
```

(Für Trainer auf der Karte ist [`challenge`](11-places-and-people.md#trainer-auf-der-karte) bequemer, das auch den Sieg registriert.)

## Die Aktionen des Spielers

| Aktion | Was sie tut | Hinweise |
|---|---|---|
| `BattleAction.fight(platz)` | benutzt eine Attacke | braucht mindestens 1 AP |
| `BattleAction.switch_to(position)` | wechselt das Pokémon | nicht, wenn es festgehalten wird |
| `BattleAction.use_item(id, position)` | benutzt ein Item | an einem Teammitglied |
| `BattleAction.throw_ball(id)` | wirft einen Ball | nur Wilde |
| `BattleAction.run()` | flieht | nur Wilde |

Sind alle AP aufgebraucht, setzt das Pokémon von selbst Verzweifler ein.

Eine unmögliche Aktion kostet nicht die Runde: Die Engine fordert sie erneut an. Nach 8 falschen Antworten in Folge löst sie `RuntimeError` aus, prüfe das Menü also gut.

## Was der Controller lesen kann

```python
battle.active(0)  # dein Pokémon im Feld
battle.active(1)  # der Gegner
battle.stage(0, pokelib.StageStat.ATTACK)  # Stärkungen
battle.weather
battle.terrain
battle.turn
battle.kind  # wild oder Trainer
battle.history.last_move()  # was davor passiert ist
```

Seite 0 ist der Spieler, Seite 1 der Gegner.

## Die Events zeigen

Alles, was geschieht, kommt als `BattleEvent` an: ein Schlüssel plus Parameter. Für einen fertigen Text gibt es `describe_battle_event`. Für die Animationen schaust du auf den Schlüssel:

```python
def animiere(e):
    if e.key == "damage":
        seite = e.number("side")
        kp = e.number("hp")
        maximum = e.number("maxHp")
        # lass den Balken sinken
```

Die nützlichsten Schlüssel: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. Die vollständige Liste sind die Einträge `battle.*` in `data/locales/it.json`.

## Kämpfe in einem Spiel mit Einzelbildern

`run` kehrt nicht zurück, bevor der Kampf zu Ende ist: perfekt im Terminal, unbequem, wenn du 60-mal pro Sekunde zeichnen musst. Benutze eine **Sitzung**: Der Kampf läuft auf eigene Rechnung, und du fragst ihn in jedem Einzelbild ab.

```python
# oder wild(player, wilde)
sitzung = game.battle_sessions.trainer(player, "youngster_joey")

# in deiner Zeichenschleife:
neuigkeit = sitzung.poll()

if isinstance(neuigkeit, pokelib.BattleStep):
    # schritt.message: der Satz
    # schritt.change: was animiert wird (kommt, geht, verliert KP, besiegt, greift an)
    ...
elif isinstance(neuigkeit, pokelib.BattlePrompt):
    # wahl.menu: Attacken, Reserve, Items, ob man fliehen kann
    # wahl.fighters: wer im Feld ist
    # wenn der Spieler gewählt hat
    sitzung.answer(pokelib.BattleAction.fight(0))
elif isinstance(neuigkeit, pokelib.BattleFinished):
    # ende.outcome; ende.error, wenn etwas schiefgelaufen ist
    ...
```

- `poll()` wartet nie: Es gibt die nächste Neuigkeit zurück, oder nichts.
- Das Menü ist schon fertig: übersetzte Namen, nur die Items, die Sinn ergeben, nur die möglichen Wechsel.
- Solange der Kampf läuft, **ändere den Spieler nicht**: Die Engine arbeitet gerade damit. Warte auf `BattleFinished`.
- Die Sitzung zu zerstören bricht den Kampf ab.

## Der Gegner: die KI

Jeder Trainer wählt seine in der Datei (`"ai": "smart"`).

| Id | Wie sie spielt |
|---|---|
| `random` | zufällig (die Wilden) |
| `greedy` | die Attacke, die am meisten Schaden macht |
| `smart` | wie `greedy`, wechselt aber das Pokémon und benutzt Heilitems |

Du willst deine eigene? Implementiere `BattleAI` und registriere sie beim Start:

```python
class Sturkopf(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("sturkopf", Sturkopf)
```

Eine KI kann auch **anstelle des Spielers** spielen (Demo, Tests, automatische Kämpfe):

```python
pilot = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wilde_pokemon), pilot)
```

## Doppelkämpfe und mehr

Wie viele Pokémon pro Seite kämpfen, ist ein Datum: in `config/battle.json`, in der Datei des Trainers oder für den einzelnen Kampf.

```python
setup = pokelib.BattleSetup.against_trainer(player, rivale, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- `choose_action` wird einmal für jedes deiner Pokémon im Feld aufgerufen; `battle.acting_slot` sagt, welches.
- Das Ziel wählst du so: `BattleAction.fight(0).at(1, 1)` (Seite 1, Platz 1).
- Manche Attacken treffen alle und richten bei jedem weniger Schaden an.
- Für einen Doppelkampf gegen Wilde übergib `against_wild` eine Liste von `Pokemon`.

## Statusveränderungen

Verbrennung, Einfrieren, Paralyse, Gift, schweres Gift und Schlaf sind **Verhaltensweisen im Code**, eines pro Klasse, nach Id registriert. Die Engine fragt in jeder Runde den Status, den das Pokémon hat, was zu tun ist.

```mermaid
flowchart TD
    turno["Beginn der Runde eines Pokémon"] --> early{"Status der Phase<br/>BeforeFlinch?"}
    early -- "ja (Schlaf, Einfrieren)" --> a1["beforeAction: kann es handeln?"]
    early -- nein --> flinch
    a1 -- ja --> flinch["Zurückschrecken"]
    a1 -- nein --> fine["Überspringt die Runde"]
    flinch --> late{"Status der Phase<br/>AfterFlinch?"}
    late -- "ja (Paralyse)" --> a2["beforeAction: kann es handeln?"]
    a2 -- ja --> mossa["Setzt die Attacke ein"]
    a2 -- nein --> fine
    late -- nein --> mossa
    mossa --> res["Am Rundenende: residualDamage"]
```

Die sechs Standardklassen (Verbrennung, Gefrierung, Lähmung, Gift, schweres Gift, Schlaf) sind schon registriert. **Die Zahlen** (Prozentsätze, Dauern, Schadensbruchteile) bleiben im JSON: Es sind die aus `battle.json`, und die Klasse liest sie von dort.

Ein Verhalten (`StatusEffect`) kann Folgendes definieren, alles optional:

| Methode | Wann die Engine sie aufruft | Basis |
|---|---|---|
| `initial_counter(random, config)` | wenn der Status angewendet wird: Dauer oder Anfangszähler | 0 |
| `phase` | ob die Prüfung zu Rundenbeginn vor oder nach dem Zurückschrecken kommt | `AfterFlinch` |
| `before_action(counter, random, config)` | zu Rundenbeginn: gibt `StatusTurn{acts, cure, event}` zurück: kann handeln, ist zu heilen, welche Meldung gezeigt wird | handelt |
| `residual_damage(counter, maxHp, config)` | am Rundenende: die abzuziehenden KP (0 = nichts) | 0 |
| `modify_speed(speed)` | wenn die Rundenreihenfolge berechnet wird | unverändert |
| `physical_attack_multiplier(config)` | wenn ein physischer Angreifer zuschlägt | 1 |
| `catch_bonus(config)` | wenn du einen Pokéball wirfst | `catchOtherStatusBonus` |
| `cured_by(status)` | wenn ein Item heilt: Das Gegengift heilt auch schweres Gift | heilt nur den eigenen |

### Einen Standardstatus ersetzen

```python
class SchwereVerbrennung(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(SchwereVerbrennung())
```

Ab jetzt nimmt die Verbrennung ein Viertel der KP und senkt den physischen Angriff auf 25 %. Wenn du die Grundregel behalten und etwas hinzufügen willst, halte eine `BurnStatusEffect` in deiner Klasse und rufe sie auf, wie bei den Events.

### Einen neuen Status hinzufügen

Du brauchst drei Dinge: **die Id in den Daten deklarieren**, **das Verhalten schreiben** und **es benutzen**.

1. In `config/battle.json` die Liste `"customStatuses": ["drowsy"]`. Die Ids dürfen nicht leer, doppelt oder gleich einer Standard-Id sein. Füge auch den Text `status.drowsy` in den Sprachen hinzu, damit du ihn auf den Bildschirmen siehst.
2. Schreibe die Klasse und registriere sie. Die Id muss deklariert worden sein, sonst löst `add` `ValueError` aus:

```python
class Schlaefrigkeit(pokelib.StatusEffect):
    def id(self):
        return "drowsy"

    def phase(self):
        return pokelib.StatusPhase.BEFORE_FLINCH

    def before_action(self, counter, random, config):
        if random.chance(50):
            return pokelib.StatusTurn(False, False, "dozing")
        return pokelib.StatusTurn()

    def modify_speed(self, speed):
        return speed * 3 // 4


game.status_effects.add(Schlaefrigkeit())
```

3. Benutze in einer Attacke, einem Item oder einer Fähigkeit `"status": "drowsy"` wie bei den Standard-Status.

`dozing` ist der Schlüssel des Kampf-Events, das erscheint, wenn das Pokémon die Runde überspringt: Deine Oberfläche kann es zeigen (die Liste der mitgelieferten steht in [Die Events zeigen](#die-events-zeigen)).

Wenn du einen Status deklarierst und vergisst, sein Verhalten zu registrieren, **passiert nichts Schlimmes**: Der Status wird angewendet, gespeichert und geladen, tut aber nichts. `game.status_effects.missing()` listet die ohne Verhalten auf: Prüfe es beim Start.

Der Spielstand merkt sich den Status als Text, neue Status werden also von selbst gespeichert und geladen. Denk aber daran, dass ein Spielstand mit `drowsy` **abgelehnt** wird, wenn du `drowsy` später aus `customStatuses` entfernst.

Aus dem Spiel kannst du `status_applied` und `status_cured` abhören (leere Events, siehe [Events](02-events.md#die-events-vom-spiel-aus-beobachten)): Das `subject` ist die Id des Status und `index` das Pokémon im Team. Sie werden nur für **deine** Pokémon ausgelöst, auf dem Kampf-Thread.

Vollständiges Beispiel: `status_effects_example`.

## Wetter und Felder

Ein Kampf kann mit einer Atmosphäre beginnen, zum Beispiel in einer Wüste:

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wilde_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

Während des Kampfes sind es die Attacken, die sie ändern. Neue kannst du in den Daten erfinden.

## Was die Engine verwaltet

Priorität und Initiative, Volltreffer, Typen, Status, Stärkungen, Wetter, Felder, Fähigkeiten, getragene Items, Mehrfachtreffer-Attacken, Zwei-Runden-Attacken, festhaltende Attacken, Verwirrung, Anziehung, Schutz, Schilde, Wandler, Mimikry, Imitator, Formen im Kampf, Fang, Flucht, Erfahrung, Basispunkte und Preisgeld.

Was `run` **nicht** von selbst tut: die Events am Kampfende (`finish_wild` bei Wilden, `challenge` bei Trainern) und die Folgen der Niederlage ([`defeat`](10-world.md#niederlage)).

Beispiele: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Weiter: [7. Text und Zufall](07-text-and-random.md)
