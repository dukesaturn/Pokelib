# 7. Events

[← Referenz](00-index.md)

Es gibt drei Familien, die sich voneinander unterscheiden.

| Familie | Was sie ist | Du schreibst sie, um... |
|---|---|---|
| `IGameEvent` | eine Regel, die in einem Moment greift | zu ändern, was passiert |
| `BattleEvent` | eine Meldung aus dem Kampf | den Kampf zu zeigen |
| `IDescriptiveEvent` | eine Szene bei angehaltener Welt | zu erzählen |

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [IGameEvent](#igameevent) | Die Regel einer Aktion (du kannst sie ersetzen) |
| [Kampf-Events](#kampf-events) | Sie werden vom `IBattleObserver` empfangen |
| [Szenen](#szenen) | Siehe [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents) |

## IGameEvent

Hat zwei Methoden: `id()` und `run(context)`. `EventContext` trägt `game`, `player`, `subject`, `index` (Position im Team, oder `kNoPartyIndex`) und `amount` (eine Menge).

Nach jeder Ausführung bekommt der Spieler das Flag `event:<id>`.

### Standard-Events

Sie sind **alle schon registriert**, wenn du den Kontext erzeugst. Sie werden mit `replace` geändert; `add` dient nur für deine eigenen Ids.

Ein Event zu ersetzen heißt, seine Regel zu ersetzen. Wenn du `shop_bought` neu schreibst und das Geld nicht abziehst, kostet der Kauf nichts und liefert nichts.

Die Klasse jedes Events hat den Namen der Id (`shop_bought` ist `ShopBoughtEvent`) und die Konstante `kId`. Sie werden alle mit `pokelib/events/StandardEvents.hpp` inkludiert.

#### Spiel und Kampf

| Id | Wann | `subject` | Was es standardmäßig tut |
|---|---|---|---|
| `new_game` | `newGame` | | Team, Beutel, Geld, Flags und Position aus `newgame.json` |
| `defeat` | `defeat().resolve` | | nimmt Geld, heilt, versetzt |
| `victory` | Trainer besiegt | Trainer-Id | Entwicklungen, Flags, Orden |
| `wild_victory`, `caught`, `fled` | Ende eines Kampfes gegen Wilde | Art | Entwicklungen |
| `trainer_challenged` | Beginn einer Herausforderung | Trainer-Id | nichts |
| `level_up` | Levelaufstieg (`index`) | Art | Freundschaft |
| `level_cap_reached` | Höchstlevel (`index`) | Art | nichts |
| `move_learn_requested` | Attacke wartet im Kampf | Art | nichts |
| `pokemon_fainted` | eines deiner Pokémon ist besiegt (`index`) | Art | Freundschaft -1 |
| `evolution` | nach einer Entwicklung | neue Art | trägt im Pokédex ein |
| `status_applied` | eines deiner Pokémon bekommt im Kampf einen Status (`index`) | Id des Status | nichts |
| `status_cured` | eines deiner Pokémon wird im Kampf von einem Status geheilt (`index`) | Id des Status | nichts |
| `badge_earned` | neuer Orden (`amount` = Level) | Id des Ordens | **erhöht den Gehorsam** |

`wild_victory`, `caught` und `fled` werden mit `battleSessions().wild` oder mit `exploration().finishWild` ausgelöst.

#### Welt

| Id | Wann | `subject` | Was es standardmäßig tut |
|---|---|---|---|
| `step_taken` | jeder Schritt | Karten-Id | Pension und Eier |
| `map_enter` | Kartenwechsel | Karten-Id | markiert die Karte als besucht |
| `map_exit` | Kartenwechsel | Karten-Id | nichts |
| `building_enter`, `building_exit` | Gebäude | Gebäude-Id | dreht den Spieler nach oben oder unten |
| `talk` | Dialog | Schlüssel des Textes | nichts |
| `item_found` | Gegenstand aufgehoben (`amount`) | Item-Id | **Beutel**, oder PC, wenn er voll ist |
| `shiny_found` | schillerndes wildes Pokémon | Art | nichts |
| `field_move_used` | Attacke zum Fortbewegen | Attacken-Id | nichts |
| `fly_to` | Fliegen | Karten-Id | versetzt den Spieler zum Ziel und dreht ihn nach unten |
| `time_of_day_changed` | Wechsel der Tageszeit | Tageszeit-Id | nichts |

#### Orte, Sammlungen und Geschichte

| Id | Wann | `subject` | Was es standardmäßig tut |
|---|---|---|---|
| `shop_bought` | `shops().buy` (`amount`) | Item-Id | **bezahlt und liefert** |
| `shop_sold` | `shops().sell` (`amount`) | Item-Id | **nimmt weg und kassiert** |
| `center_healed` | `center().heal` | Karten-Id | **heilt** und merkt sich das Center |
| `pc_opened` | `center().openPc` | Karten-Id | **öffnet die Box** mit Platz |
| `pc_deposit` | `center().deposit` (`index`) | Art | **legt ab** |
| `pc_withdraw` | `center().withdraw` (`index` Box, `amount` Feld) | Art | **holt heraus** |
| `quest_started` | `quests().start` | Quest-Id | **startet** die Quest |
| `quest_completed` | `quests().complete` | Quest-Id | **Belohnungen** und Abschluss |
| `pokemon_received` | `gifts().give` | Art | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | Art | Flag `has_starter` |
| `trade_completed` | Tausch, einmal pro Spieler | erhaltene Art | Pokédex |
| `egg_hatched` | Ei geschlüpft (`index`) | Art | Pokédex, Freundschaft 120 |
| `item_used` | `useOnParty` | Item-Id | nichts |
| `friendship_changed` | Freundschaft (`index`) | Art | nichts |
| `story_flag_set` | neues Flag | das Flag | nichts |
| `game_won` | Liga gewonnen | `champion` | nichts |
| `game_saved` | `saveGame` | Karten-Id | nichts |
| `game_loaded` | Laden | | wenn die Karte nicht existiert, bringt es dich an den Anfang zurück |
| `heal_party` | von einer Karte aus | | heilt das Team |
| `hall_of_fame` | von einer Karte aus | | Orden `champion`, 20000, `game_won` |

Die Events „nichts“ existieren, damit du sie füllst (Texte, Sounds, Szenen), und lassen sich [beobachten](../guide/02-events.md#die-events-vom-spiel-aus-beobachten), ohne sie zu ersetzen.

### Deklaration

```cpp
inline constexpr std::size_t kNoPartyIndex = static_cast<std::size_t>(-1);

struct EventPayload {
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

struct EventContext {
    IGameContext& game;
    Player& player;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

class IGameEvent {
public:
    std::string id() const;
    void run(EventContext& context);
};
```

### Beispiel

Von Grund auf ersetzen:

```cpp
class SanfteNiederlage final : public IGameEvent {
public:
    std::string id() const override {
        return DefeatEvent::kId;
    }

    void run(EventContext& context) override {
        context.player.healAll();
    }
};
```

```cpp
game.events().replace(std::make_unique<SanfteNiederlage>());
```

Die Grundregel behalten und eine hinzufügen:

```cpp
class SiegMitPreis final : public IGameEvent {
public:
    std::string id() const override {
        return VictoryEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        context.player.bag().add("potion", 1);
    }

private:
    VictoryEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<SiegMitPreis>());
```

Um etwas zu einem Event hinzuzufügen, das nichts tut, genügt es, es zu ersetzen:

```cpp
class KartenMusik final : public IGameEvent {
public:
    std::string id() const override {
        return MapEnterEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        std::cout << "Musik von " << context.subject << "\n";
    }

private:
    MapEnterEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<KartenMusik>());
```

Es gibt **nur ein Event pro Id**. Wenn du zwei Reaktionen brauchst, lege sie in dieselbe Klasse.

### Karten-Events

Das sind Events mit einer eigenen Id, die in der Karte steht: Sie werden beim Schritt oder bei der Aktionstaste ausgelöst. Der Text ist der Schlüssel `event.<id>`. `events().missing()` listet die vergessenen auf. Siehe den [Leitfaden](../guide/11-places-and-people.md#ein-event-schreiben).

### Was du damit tun kannst

Ziele, Musik pro Karte, Statistiken, automatisches Speichern, eigene Wirtschaftsregeln.

## Kampf-Events

Sie werden vom `IBattleObserver` empfangen. `describeBattleEvent(event, localization)` verwandelt sie in Sätze.

| Moment | Schlüssel |
|---|---|
| Beginn und Ende | `start_wild`, `start_trainer`, `battle_won`, `battle_lost`, `ran_away`, `cannot_escape`, `money_gained` |
| Feld | `send_out`, `switch_out`, `fainted`, `form_changed`, `transformed`, `move_copied` |
| Attacken | `move_used`, `missed`, `no_effect`, `no_moves_left`, `charging`, `hit_count`, `one_hit_ko` |
| Schaden | `damage`, `critical`, `super_effective`, `not_very_effective`, `drained`, `recoil`, `hurt_itself`, `residual_damage` |
| Status | `status_inflicted`, `status_failed`, `status_cured`, `asleep`, `woke_up`, `frozen_solid`, `thawed`, `full_paralysis`, `flinched` |
| flüchtige Status | `confusion_inflicted`, `confused`, `confusion_ended`, `infatuated`, `in_love`, `immobilized_by_love`, `trapped`, `trap_damage`, `trap_ended` |
| Werte | `stat_rose`, `stat_rose_sharply`, `stat_fell`, `stat_fell_sharply`, `stat_cant_go_higher`, `stat_cant_go_lower` |
| Schutz | `protect_up`, `protected`, `protect_failed`, `screen_up`, `screen_ended` |
| Wetter und Feld | `weather_started`, `weather_ended`, `weather_damage`, `terrain_started`, `terrain_ended`, `terrain_heal`, `terrain_blocked` |
| Fähigkeiten und Items | `ability_activated`, `ability_immune`, `ability_blocked`, `held_item_used`, `held_item_heal`, `held_item_survived`, `held_item_recoil`, `held_item_contact` |
| Beutel und Fang | `item_used`, `foe_item_used`, `hp_restored`, `revived`, `ball_thrown`, `ball_shakes`, `broke_free`, `caught`, `sent_to_pc` |
| Wachstum | `exp_gained`, `level_up`, `move_learned`, `wants_to_learn` |

Die häufigsten Parameter sind `side`, `slot`, `index`, `species`, `nickname`, `hp`, `maxHp`, `move` und `amount`. Prüfe mit `has`, bevor du sie liest.

**Ersetzen:** Die Sätze werden in `locales/` unter dem Eintrag `battle.<schluessel>` geändert. Die Schlüssel sind fest.

## Szenen

Siehe [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents). Sie werden hinzugefügt, aber nicht ersetzt. Es gibt keine fertigen Szenen.
