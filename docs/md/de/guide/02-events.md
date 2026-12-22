# 2. Events: die Spielregeln

[Italiano](../../it/guide/02-events.md) · [English](../../en/guide/02-events.md) · [Français](../../fr/guide/02-events.md) · [Español](../../es/guide/02-events.md) · [Index](../00-index.md) · [Event-Referenz](../reference/07-events.md)

Ein Event ist eine kleine Klasse, die sagt, **was in einem bestimmten Moment passiert**: wenn du gewinnst, wenn du kaufst, wenn du eine Karte betrittst. Die Bibliothek registriert 46 fertige. Du kannst sie ersetzen, erweitern oder durch eigene ergänzen.

Das ist der wichtigste Weg, das Spiel zu deinem zu machen, ohne die Bibliothek anzufassen.

## Wie es funktioniert

```mermaid
flowchart LR
    tu["Dein Spiel: shops().buy"] --> servizio["Der Service prüft, ob es geht"]
    servizio --> evento["Event shop_bought"]
    evento --> effetto["Geld und Items bewegen sich"]
```

Der Service prüft. Das Event handelt. Wenn du das Event änderst, änderst du die Regel.

## Dein erstes Event

Drei Schritte: Schreibe die Klasse, registriere sie beim Start, lass es ausführen.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class SanfteNiederlage final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::DefeatEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.healAll();
    }
};
```

```cpp
game->events().replace(std::make_unique<SanfteNiederlage>());
```

Ab jetzt kostet Verlieren kein Geld und versetzt dich nirgendwohin.

| Methode | Wann du sie benutzt |
|---|---|
| `replace` | für eine Id, die schon existiert (alle Standard-Ids) |
| `add` | für eine neue, eigene Id. Fehler, wenn es sie schon gibt |
| `run(player, id, subject)` | um es von Hand auszulösen. Fehler, wenn die Id nicht existiert |

Registriere deine Events **gleich nach `createGameContext`**, vor `newGame` und vor dem Laden eines Spielstands.

## Was in `run` ankommt

| Feld | Was es ist |
|---|---|
| `c.game` | alle Services |
| `c.player` | der Spieler |
| `c.subject` | worum es geht: Art, Item, Karte, Trainer |
| `c.index` | die Position im Team, wenn nötig |
| `c.amount` | eine Menge, zum Beispiel wie viele du gekauft hast |

## Hinzufügen, ohne die Grundregel zu verlieren

`replace` wirft die Standardregel weg. Um sie zu behalten, rufe sie aus deinem Event auf:

```cpp
class KartenMusik final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::MapEnterEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        std::cout << "Musik von " << c.subject << '\n';
    }

private:
    pokelib::MapEnterEvent base_;
};
```

```cpp
game->events().replace(std::make_unique<KartenMusik>());
```

Jede Id hat **nur ein Event**. Wenn du zwei Reaktionen willst, lege sie in dieselbe Klasse.

## Deinem Event geben, was es braucht

Dein Event ist ein eigenes Objekt: Übergib ihm im Konstruktor dein Audiosystem, die Menüs, was du willst.

```cpp
struct Sounds {
    void spiele(const std::string& name) {
        std::cout << "Sound " << name << '\n';
    }
};

class OrdenFanfare final : public pokelib::IGameEvent {
public:
    explicit OrdenFanfare(Sounds& sounds) : sounds_(sounds) {}

    std::string id() const override {
        return pokelib::BadgeEarnedEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        sounds_.spiele("orden_" + c.subject);
    }

private:
    Sounds& sounds_;
    pokelib::BadgeEarnedEvent base_;
};
```

```cpp
Sounds sounds;
game->events().replace(std::make_unique<OrdenFanfare>(sounds));
```

`sounds` muss so lange leben wie `game`.

## Welche Momente es gibt

Die Id `shop_bought` entspricht der Klasse `pokelib::ShopBoughtEvent` mit der Konstante `kId`. Das gilt für alle.

### Die, die eine Regel enthalten

Wenn du sie ersetzt, **musst du das selbst tun**.

| Id | Wird ausgelöst, wenn | Standardregel |
|---|---|---|
| `new_game` | `newGame` | Ausstattung aus `newgame.json` |
| `defeat` | `defeat().resolve` | nimmt Geld, heilt, bringt dich zurück |
| `victory` | du schlägst einen Trainer | Entwicklungen, Flags, Orden |
| `wild_victory`, `caught`, `fled` | ein Kampf gegen Wilde endet | Entwicklungen |
| `level_up` | ein Level steigt | mehr Freundschaft |
| `pokemon_fainted` | eines deiner Pokémon wird besiegt | Freundschaft -1 |
| `evolution` | eine Entwicklung | Pokédex |
| `step_taken` | ein Schritt | Pension und Eier |
| `egg_hatched` | ein Ei schlüpft | Pokédex, Freundschaft 120 |
| `shop_bought`, `shop_sold` | `shops().buy`, `sell` | Geld und Items bewegen sich |
| `center_healed` | `center().heal` | heilt und merkt sich das Center |
| `pc_deposit`, `pc_withdraw` | `center().deposit`, `withdraw` | verschiebt das Pokémon |
| `quest_started`, `quest_completed` | `quests()` | startet, belohnt und schließt ab |
| `pokemon_received`, `trade_completed` | Geschenke und Tausch | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | Flag `has_starter` |
| `map_enter` | du erreichst eine Karte | Karte besucht, nützlich für Fliegen |
| `building_enter`, `building_exit`, `fly_to` | Gebäude und Fliegen | dreht den Spieler; `fly_to` versetzt ihn auch zum Ziel |
| `game_loaded` | du lädst einen Spielstand | wenn die Karte nicht mehr existiert, geht es zum Anfang zurück |
| `item_found` | du hebst ein Item vom Boden auf | legt es in den Beutel oder, wenn dieser voll ist, in den PC |
| `badge_earned` | neuer Orden | erhöht den Gehorsam (das Level kommt vom Arenaleiter) |
| `pc_opened` | `center().openPc` | öffnet den PC bei der Box, die Platz hat |
| `heal_party`, `hall_of_fame` | du setzt sie auf eine Karte | heilen; Belohnungen der Liga |

### Die, die zum Füllen bereitstehen

Standardmäßig tun sie nichts. Sie sind die Plätze für Texte, Sounds, Szenen und Ziele, und man kann sie [beobachten](#die-events-vom-spiel-aus-beobachten).

| Id | Wird ausgelöst, wenn |
|---|---|
| `map_exit` | du eine Karte verlässt |
| `talk` | du mit jemandem sprichst |
| `status_applied`, `status_cured` | eines deiner Pokémon im Kampf eine Statusveränderung bekommt oder verliert (`subject` ist die Id des Status) |
| `shiny_found` | ein schillerndes Pokémon erscheint |
| `trainer_challenged` | eine Herausforderung beginnt |
| `game_won` | Liga gewonnen |
| `level_cap_reached`, `move_learn_requested` | Höchstlevel, Attacke wartet |
| `friendship_changed`, `item_used` | Freundschaft, Item benutzt |
| `field_move_used` | Surfer und Ähnliches |
| `time_of_day_changed` | die Tageszeit wechselt |
| `story_flag_set`, `game_saved` | neues Flag, Speichern |

## Die Events vom Spiel aus beobachten

Auch die leeren Events lassen sich beobachten: Das Spiel abonniert und bekommt **nach** jedem Event, egal welchem, eine Benachrichtigung mit Id, `subject`, `index` und `amount`.

```cpp
const int handle = game->events().addObserver(
    [](const pokelib::EventNotice& notice, const pokelib::Player& player) {
        if (notice.id == "badge_earned")
            ordenZeigen(notice.subject);
        if (notice.id == "map_enter")
            musikWechseln(notice.subject);
    });
```

`removeObserver(handle)` entfernt sie. Die Funktion läuft auf dem Thread, der das Event ausgelöst hat: Mit `battleSessions()` starten die Events des Kampfes vom Kampf-Thread aus, lege die Meldungen also in eine Warteschlange, statt dort zu zeichnen.

## Warum wird mein Event nicht ausgelöst?

Die Events werden von den **Services** ausgelöst. Wenn du die Modelle oder die unteren Ebenen aufrufst, überspringst du sie.

| Wenn du aufrufst | Wird nicht ausgelöst | Rufe stattdessen auf |
|---|---|---|
| `pokemon.evolveTo` | `evolution` | `evolutions().evolve` |
| `pokemon.changeFriendship` | `friendship_changed` | `friendship().change` |
| `player.receivePokemon` | `pokemon_received` | `gifts().give` |
| `player.depositToPc` | `pc_deposit` | `center().deposit` |
| `player.setFlag` | `story_flag_set` | `story().set` |
| `world().move` | `step_taken`, `map_enter` | `exploration().step` |
| `itemService().useFromBag` | `item_used` | `itemService().useOnParty` |
| `battleEngine().run` gegen Wilde | `wild_victory`, `caught`, `fled` | füge `exploration().finishWild` hinzu |
| `saveService().save` | `game_saved` | `saveService().saveGame` |

Mit `battleSessions()` läuft der Kampf auf einem anderen Thread, und damit auch die Events, die während des Kampfes ausgelöst werden.

## Events auf der Karte

Das sind Events mit einer eigenen Id, die in der Datei der Karte steht: ein Schild, eine Story-Begegnung, der Starter. Siehe [Menschen, Orte und Geschichte](11-places-and-people.md#events).

## Die anderen beiden „Events“

| Name | Was es ist | Wo |
|---|---|---|
| `BattleEvent` | eine Kampfmeldung („hat Glut eingesetzt“), die gezeigt werden soll | [Kämpfe](06-battles.md#die-events-zeigen) |
| `IDescriptiveEvent` | eine Szene bei angehaltener Welt (Einleitung, Zeremonie) | [Szenen](11-places-and-people.md#szenen-die-die-welt-anhalten) |

## Den Rest ändern

Die Events decken die Regeln ab. Für alles andere:

| Ich will ändern | Wie |
|---|---|
| Zahlen, Arten, Karten, Texte | die [JSON-Daten](09-your-content.md) |
| die Entscheidungen im Kampf | dein `IBattleController` |
| die gegnerische KI | `battleAis().add`, [hier](06-battles.md#der-gegner-die-ki) |
| wann eine Aktion erlaubt ist | eine eigene Klasse, [die den Service umhüllt](../reference/00-index.md#die-hülle) |

Die Services lassen sich innerhalb der Bibliothek nicht ersetzen: `createGameContext` erzeugt sie selbst.

Weiter: [3. Pokémon](03-pokemon.md)
