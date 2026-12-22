# 1. Erste Schritte

[Italiano](../../it/guide/01-first-steps.md) · [English](../../en/guide/01-first-steps.md) · [Français](../../fr/guide/01-first-steps.md) · [Español](../../es/guide/01-first-steps.md) · [Index](../00-index.md)

## Was die Bibliothek tut und was du tust

| Pokélib übernimmt | Du übernimmst |
|---|---|
| Werte, Erfahrung, Entwicklungen | Grafik, Animationen, Sound |
| den ganzen Kampf, Runde für Runde | die Menüs, in denen der Spieler wählt |
| Kollisionen, Türen, wilde Begegnungen | die Kamera und die Steuerung |
| Läden, Quests, Spielstände | wann und wie alles gezeigt wird |

Du musst weder Regeln noch die Kampfschleife schreiben. Du lieferst zwei Dinge: die **Entscheidungen** des Spielers und die **Darstellung** dessen, was passiert.

## Die Idee in einer Minute

**Pokélib entscheidet, du fragst und zeichnest.** Dein gesamter Code liegt an vier Stellen:

| Du schreibst | Dient dazu | Pflicht? |
|---|---|---|
| die Spielschleife | Tasten lesen, einen Service aufrufen, zeichnen | ja ([12](12-game-loop.md)) |
| `IBattleController` und `IBattleObserver`, oder eine Sitzung | die Attacken wählen und den Kampf zeigen | ja ([6](06-battles.md)) |
| deine JSON-Daten | Karten, Städte, Läden, Trainer, Quests, Starter, Texte | ja für die Welt: `data/` enthält die 151 Arten, die Attacken und die Regeln, aber keine Spielinhalte ([9](09-your-content.md)) |
| deine Events | ändern, was in einem Moment des Spiels passiert | nein ([2](02-events.md)) |

Jede Aktion geht denselben Weg:

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

Du **fragst**, ob es geht, du **tust** es, und die Bibliothek führt das [Event](02-events.md) aus, das die Regel enthält.

## Was du brauchst

Einen C++23-Compiler (getestet mit GCC 15, vorerst nur Linux), CMake 3.25+, Conan 2 (bringt `nlohmann_json` mit) und Ninja.

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## In dein Spiel einbinden

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(mein_spiel main.cpp)
target_link_libraries(mein_spiel PRIVATE pokelib::pokelib)
```

Alternativ `cmake --install` und dann `find_package(pokelib 0.1 REQUIRED)`.

## Der Spielkontext

Alles beginnt mit einem einzigen Objekt:

```cpp
pokelib::GameOptions options;
options.language = "de";   // wenn du es nicht schreibst, ist es "en"
options.randomSeed = 42;   // entferne es, damit die Spiele immer anders sind
auto game = pokelib::createGameContext(options);
```

`game` ist dein Zugangspunkt zu allem: Du fragst ihn nach einem **Service** und benutzt ihn. Beim Start lädt und prüft er die Daten; ist eine Datei falsch, wirft er `pokelib::DataError` und sagt dir, welche Datei und welches Feld.

> **Regel zum Merken:** Halte `game` am Leben, solange du etwas benutzt, das aus ihm hervorgegangen ist (Pokémon, Spieler, Kämpfe).

## Das erste Programm

Ein Spieler, ein Starter und sein Name auf dem Bildschirm:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "Rot");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Lv. "
              << starter.level() << "  KP " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

Hier sind schon die drei Schritte, die du immer wiederholen wirst: **einen Service anfordern**, **ihn aufrufen**, **das Ergebnis übersetzen**, bevor du es zeigst.

`state` ist dein Spielstand: Darin stecken der Spieler, die Spielzeit, die Weltuhr und die Einstellungen. Das ist es, was du speichern wirst.

## Die Services

| Service | Wofür | Kap. |
|---|---|---|
| `pokemonFactory()` | Pokémon erzeugen | [3](03-pokemon.md) |
| `trainerFactory()` | Spieler und Trainer erzeugen | [4](04-trainers.md) |
| `breeding()`, `pokemonTrade()` | Pension, Eier, Tausch | [4](04-trainers.md) |
| `evolutions()`, `friendship()`, `gifts()` | Entwicklungen, Freundschaft, geschenkte Pokémon | [3](03-pokemon.md), [4](04-trainers.md) |
| `events()` | [die Spielregeln ändern](02-events.md) | [2](02-events.md) |
| `itemService()` | Items benutzen | [5](05-items.md) |
| `battleEngine()`, `battleSessions()`, `battleAis()` | Kämpfe und KIs | [6](06-battles.md) |
| `localization()`, `random()` | Text und Zufallszahlen | [7](07-text-and-random.md) |
| `saveService()`, `saveSlots(ordner)` | Spielstände | [8](08-saving.md) |
| `data()` | Arten, Attacken, Items... lesen | [9](09-your-content.md) |
| `world()`, `encounters()` | Karten und wilde Pokémon | [10](10-world.md) |
| `timeOfDay()`, `clock()`, `defeat()` | Tageszeit, Uhr, Niederlage | [10](10-world.md) |
| `shops()`, `center()` | Läden, Heilung, PC | [11](11-places-and-people.md) |
| `trainerEncounters()`, `interactions()` | Trainer, Personen, Gegenstände am Boden | [11](11-places-and-people.md) |
| `story()`, `quests()`, `events()`, `descriptiveEvents()` | die Geschichte | [11](11-places-and-people.md) |
| `exploration()` | „ich habe oben gedrückt“: er erledigt alles | [12](12-game-loop.md) |

## Fehler

| Exception | Wann |
|---|---|
| `DataError` | fehlende oder falsche Daten, unbekannte Id |
| `SaveError` | Spielstand unlesbar oder nicht schreibbar |
| `WorldError` | du hast etwas Unmögliches verlangt (außerhalb eines Centers heilen) |

Fast jede Aktion, die scheitern kann, hat eine Frage, die du vorher stellen kannst (`canEnter`, `canUse`, `canBuy`...): Benutze sie, um Menüeinträge ein- und auszuschalten.

## Wenn du dich verirrst

In `examples/` liegt für jede Funktion ein kleines ausführbares Programm, und in `game_template/` ein vollständiges Spiel zum Abschreiben.

Weiter: [2. Events](02-events.md)
