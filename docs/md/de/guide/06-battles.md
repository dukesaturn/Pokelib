# 6. Kämpfe

[Italiano](../../it/guide/06-battles.md) · [English](../../en/guide/06-battles.md) · [Français](../../fr/guide/06-battles.md) · [Español](../../es/guide/06-battles.md) · [Index](../00-index.md)

Die Kampfschleife ist schon geschrieben. Du beantwortest zwei Fragen: **Was tut der Spieler?** und **Wie zeige ich, was passiert?**

```mermaid
sequenceDiagram
    participant G as Dein Spiel
    participant M as Kampf-Engine
    G->>M: run(setup, controller, observer)
    loop jede Runde
        M->>G: chooseAction (controller)
        M->>G: onEvent, onEvent... (observer)
    end
    M-->>G: Ergebnis: gewonnen, verloren, gefangen, geflohen
```

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| Kampf im Terminal oder Test | `battleEngine().run(setup, controller, observer)` |
| Kampf in einem Spiel mit Einzelbildern | `battleSessions().wild(player, wilde)` |
| Trainer auf der Karte | `trainerEncounters().challenge(player, id, controller, observer)` |
| einen automatischen Spieler | `createAiController(battleAis().create("smart"))` |

- **Events, die ausgelöst werden:** `level_up`, `pokemon_fainted`, `move_learn_requested`; am Ende `victory`, `wild_victory`, `caught` oder `fled`
- **Das kannst du ändern:** Controller, Observer und KI mit eigenen Klassen; Zahlen und Wetter in `battle.json`
- **Alle Details:** [Kampf](../reference/03-battle.md)

## Der einfachste Kampf

Die Entscheidungen liegen im **Controller**, die Darstellung im **Observer**:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

struct ErsteAttacke : IBattleController {
    BattleAction chooseAction(const Battle&) override {
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& b) override {
        return *b.trainer(0).firstAbleIndex();
    }
};

struct Ausgabe : IBattleObserver {
    const ILocalizationService& text;

    explicit Ausgabe(const ILocalizationService& t) : text(t) {}

    void onEvent(const BattleEvent& e) override {
        std::cout << describeBattleEvent(e, text) << '\n';
    }
};

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rot");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));

    ErsteAttacke controller;
    Ausgabe observer(game->localization());
    const BattleOutcome ergebnis = game->battleEngine().run(
        BattleSetup::againstWild(state.player(), game->pokemonFactory().create("pidgey", 4)),
        controller, observer);

    game->defeat().resolve(state.player(), ergebnis);   // wenn du verloren hast, wendet es die Folgen an
}
```

Das ist die niedrigste Kontrollebene: `run` führt den Kampf aus, sonst nichts. Rufe nach einem Kampf gegen Wilde `finishWild` auf, das `wild_victory`, `caught` oder `fled` auslöst (und damit die Entwicklungen):

```cpp
const std::vector<pokelib::Pokemon> gegner{game->pokemonFactory().create("pidgey", 4)};
const auto resultat = game->battleEngine().run(
    pokelib::BattleSetup::againstWild(player, gegner), controller, observer);
game->exploration().finishWild(player, resultat, gegner);
game->defeat().resolve(player, resultat);
```

`battleSessions().wild` macht das schon von selbst.

Gegen einen Trainer ändert sich nur die Vorbereitung:

```cpp
pokelib::Npc rivale = game->trainerFactory().createNpc("rival_blue");
game->battleEngine().run(pokelib::BattleSetup::againstTrainer(player, rivale), controller,
                         observer);
```

(Für Trainer auf der Karte ist [`challenge`](11-places-and-people.md#trainer-auf-der-karte) bequemer, das auch den Sieg registriert.)

## Die Aktionen des Spielers

| Aktion | Was sie tut | Hinweise |
|---|---|---|
| `BattleAction::fight(platz)` | benutzt eine Attacke | braucht mindestens 1 AP |
| `BattleAction::switchTo(position)` | wechselt das Pokémon | nicht, wenn es festgehalten wird |
| `BattleAction::useItem(id, position)` | benutzt ein Item | an einem Teammitglied |
| `BattleAction::throwBall(id)` | wirft einen Ball | nur Wilde |
| `BattleAction::run()` | flieht | nur Wilde |

Sind alle AP aufgebraucht, setzt das Pokémon von selbst Verzweifler ein.

Eine unmögliche Aktion kostet nicht die Runde: Die Engine fordert sie erneut an. Nach 8 falschen Antworten in Folge wirft sie `std::runtime_error`, prüfe das Menü also gut.

## Was der Controller lesen kann

```cpp
battle.active(0);                              // dein Pokémon im Feld
battle.active(1);                              // der Gegner
battle.stage(0, pokelib::StageStat::Attack);   // Stärkungen
battle.weather();
battle.terrain();
battle.turn();
battle.kind();                 // wild oder Trainer
battle.history().lastMove();   // was davor passiert ist
```

Seite 0 ist der Spieler, Seite 1 der Gegner.

## Die Events zeigen

Alles, was geschieht, kommt als `BattleEvent` an: ein Schlüssel plus Parameter. Für einen fertigen Text gibt es `describeBattleEvent`. Für die Animationen schaust du auf den Schlüssel:

```cpp
void animiere(const pokelib::BattleEvent& e) {
    if (e.key() == "damage") {
        const int seite = e.number("side");
        const int kp = e.number("hp");
        const int maximum = e.number("maxHp");
        // lass den Balken sinken
    }
}
```

Die nützlichsten Schlüssel: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. Die vollständige Liste sind die Einträge `battle.*` in `data/locales/it.json`.

## Kämpfe in einem Spiel mit Einzelbildern

`run` kehrt nicht zurück, bevor der Kampf zu Ende ist: perfekt im Terminal, unbequem, wenn du 60-mal pro Sekunde zeichnen musst. Benutze eine **Sitzung**: Der Kampf läuft auf eigene Rechnung, und du fragst ihn in jedem Einzelbild ab.

```cpp
// oder wild(player, wilde)
auto sitzung = game->battleSessions().trainer(player, "youngster_joey");

// in deiner Zeichenschleife:
if (auto neuigkeit = sitzung->poll()) {
    if (auto* schritt = std::get_if<pokelib::BattleStep>(&*neuigkeit)) {
        // schritt->message: der Satz
        // schritt->change: was animiert wird (kommt, geht, verliert KP, besiegt, greift an)
    } else if (auto* wahl = std::get_if<pokelib::BattlePrompt>(&*neuigkeit)) {
        // wahl->menu: Attacken, Reserve, Items, ob man fliehen kann
        // wahl->fighters: wer im Feld ist
        sitzung->answer(pokelib::BattleAction::fight(0));   // wenn der Spieler gewählt hat
    } else if (auto* ende = std::get_if<pokelib::BattleFinished>(&*neuigkeit)) {
        // ende->outcome; ende->error, wenn etwas schiefgelaufen ist
    }
}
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

Du willst deine eigene? Implementiere `IBattleAI` und registriere sie beim Start:

```cpp
struct Sturkopf : pokelib::IBattleAI {
    pokelib::BattleAction chooseAction(const pokelib::Battle&, std::size_t,
                                       std::size_t) override {
        return pokelib::BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const pokelib::Battle& b, std::size_t seite) override {
        return *b.trainer(seite).firstAbleIndex();
    }
};

game->battleAis().add("sturkopf", [](const pokelib::IDataRepository&, pokelib::IRandom&) {
    return std::make_unique<Sturkopf>();
});
```

Eine KI kann auch **anstelle des Spielers** spielen (Demo, Tests, automatische Kämpfe):

```cpp
auto pilot = pokelib::createAiController(game->battleAis().create("greedy"));
game->battleEngine().run(pokelib::BattleSetup::againstWild(player, wildes), *pilot);
```

## Doppelkämpfe und mehr

Wie viele Pokémon pro Seite kämpfen, ist ein Datum: in `config/battle.json`, in der Datei des Trainers oder für den einzelnen Kampf.

```cpp
game->battleEngine().run(
    pokelib::BattleSetup::againstTrainer(player, rivale).withActivePerSide(2), controller,
    observer);
```

- `chooseAction` wird einmal für jedes deiner Pokémon im Feld aufgerufen; `battle.actingSlot()` sagt, welches.
- Das Ziel wählst du so: `BattleAction::fight(0).at(1, 1)` (Seite 1, Platz 1).
- Manche Attacken treffen alle und richten bei jedem weniger Schaden an.
- Für einen Doppelkampf gegen Wilde übergib `againstWild` einen `std::vector<Pokemon>`.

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

Die sechs Standardklassen liegen in `include/pokelib/status/` (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) und werden von selbst registriert. **Die Zahlen** (Prozentsätze, Dauern, Schadensbruchteile) bleiben im JSON: Es sind die aus `battle.json`, und die Klasse liest sie von dort.

Ein Verhalten (`IStatusEffect`) kann Folgendes definieren, alles optional:

| Methode | Wann die Engine sie aufruft | Basis |
|---|---|---|
| `initialCounter(random, config)` | wenn der Status angewendet wird: Dauer oder Anfangszähler | 0 |
| `phase()` | ob die Prüfung zu Rundenbeginn vor oder nach dem Zurückschrecken kommt | `AfterFlinch` |
| `beforeAction(counter, random, config)` | zu Rundenbeginn: gibt `StatusTurn{acts, cure, event}` zurück: kann handeln, ist zu heilen, welche Meldung gezeigt wird | handelt |
| `residualDamage(counter, maxHp, config)` | am Rundenende: die abzuziehenden KP (0 = nichts) | 0 |
| `modifySpeed(speed)` | wenn die Rundenreihenfolge berechnet wird | unverändert |
| `physicalAttackMultiplier(config)` | wenn ein physischer Angreifer zuschlägt | 1 |
| `catchBonus(config)` | wenn du einen Pokéball wirfst | `catchOtherStatusBonus` |
| `curedBy(status)` | wenn ein Item heilt: Das Gegengift heilt auch schweres Gift | heilt nur den eigenen |

### Einen Standardstatus ersetzen

```cpp
#include "pokelib/status/StandardStatuses.hpp"

class SchwereVerbrennung final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return pokelib::BurnStatusEffect::kId;
    }

    double physicalAttackMultiplier(const pokelib::BattleConfig&) const override {
        return 0.25;
    }

    int residualDamage(int&, int maxHp, const pokelib::BattleConfig&) const override {
        return std::max(1, maxHp / 4);
    }
};

game->statusEffects().replace(std::make_unique<SchwereVerbrennung>());
```

Ab jetzt nimmt die Verbrennung ein Viertel der KP und senkt den physischen Angriff auf 25 %. Wenn du die Grundregel behalten und etwas hinzufügen willst, halte eine `BurnStatusEffect` in deiner Klasse und rufe sie auf, wie bei den Events.

### Einen neuen Status hinzufügen

Du brauchst drei Dinge: **die Id in den Daten deklarieren**, **das Verhalten schreiben** und **es benutzen**.

1. In `config/battle.json` die Liste `"customStatuses": ["drowsy"]`. Die Ids dürfen nicht leer, doppelt oder gleich einer Standard-Id sein. Füge auch den Text `status.drowsy` in den Sprachen hinzu, damit du ihn auf den Bildschirmen siehst.
2. Schreibe die Klasse und registriere sie. Die Id muss deklariert worden sein, sonst wirft `add` `std::invalid_argument`:

```cpp
class Schlaefrigkeit final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return "drowsy";
    }

    pokelib::StatusPhase phase() const override {
        return pokelib::StatusPhase::BeforeFlinch;
    }

    pokelib::StatusTurn beforeAction(int&, pokelib::IRandom& random,
                                     const pokelib::BattleConfig&) const override {
        if (random.chance(50))
            return {false, false, "dozing"};
        return {};
    }

    int modifySpeed(int speed) const override {
        return speed * 3 / 4;
    }
};

game->statusEffects().add(std::make_unique<Schlaefrigkeit>());
```

3. Benutze in einer Attacke, einem Item oder einer Fähigkeit `"status": "drowsy"` wie bei den Standard-Status.

`dozing` ist der Schlüssel des Kampf-Events, das erscheint, wenn das Pokémon die Runde überspringt: Deine Oberfläche kann es zeigen (die Liste der mitgelieferten steht in [Die Events zeigen](#die-events-zeigen)).

Wenn du einen Status deklarierst und vergisst, sein Verhalten zu registrieren, **passiert nichts Schlimmes**: Der Status wird angewendet, gespeichert und geladen, tut aber nichts. `game->statusEffects().missing()` listet die ohne Verhalten auf: Prüfe es beim Start.

Der Spielstand merkt sich den Status als Text, neue Status werden also von selbst gespeichert und geladen. Denk aber daran, dass ein Spielstand mit `drowsy` **abgelehnt** wird, wenn du `drowsy` später aus `customStatuses` entfernst.

Aus dem Spiel kannst du `status_applied` und `status_cured` abhören (leere Events, siehe [Events](02-events.md#die-events-vom-spiel-aus-beobachten)): Das `subject` ist die Id des Status und `index` das Pokémon im Team. Sie werden nur für **deine** Pokémon ausgelöst, auf dem Kampf-Thread.

Vollständiges Beispiel: `status_effects_example`.

## Wetter und Felder

Ein Kampf kann mit einer Atmosphäre beginnen, zum Beispiel in einer Wüste:

```cpp
auto setup = pokelib::BattleSetup::againstWild(player, wildes)
                 .withWeather("sandstorm")   // rain, sun, sandstorm, hail
                 .withTerrain("grassy");     // grassy, electric, misty
```

Während des Kampfes sind es die Attacken, die sie ändern. Neue kannst du in den Daten erfinden.

## Was die Engine verwaltet

Priorität und Initiative, Volltreffer, Typen, Status, Stärkungen, Wetter, Felder, Fähigkeiten, getragene Items, Mehrfachtreffer-Attacken, Zwei-Runden-Attacken, festhaltende Attacken, Verwirrung, Anziehung, Schutz, Schilde, Wandler, Mimikry, Imitator, Formen im Kampf, Fang, Flucht, Erfahrung, Basispunkte und Preisgeld.

Was `run` **nicht** von selbst tut: die Events am Kampfende (`finishWild` bei Wilden, `challenge` bei Trainern) und die Folgen der Niederlage ([`defeat()`](10-world.md#niederlage)).

Beispiele: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Weiter: [7. Text und Zufall](07-text-and-random.md)
