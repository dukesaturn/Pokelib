# 11. Menschen, Orte und Geschichte

[Italiano](../../it/guide/11-places-and-people.md) · [English](../../en/guide/11-places-and-people.md) · [Français](../../fr/guide/11-places-and-people.md) · [Español](../../es/guide/11-places-and-people.md) · [Index](../00-index.md)

Hier erwacht die Karte zum Leben. Alles hängt sich an Karten und Gebäude; dein Spiel zeigt die Menüs.

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| kaufen | `shops().buy(player, "potion", 3)` |
| heilen | `center().heal(player)` |
| wissen, wer dich sieht | `trainerEncounters().spotter(player)` |
| eine Tatsache festhalten | `story().set(player, "has_starter")` |
| Quests verwalten | `quests().advance(player)` |
| sprechen und aufheben | `interactions().interact(player)` |

- **Events, die ausgelöst werden:** `shop_bought`, `center_healed`, `pc_deposit`, `trainer_challenged`, `victory`, `badge_earned`, `quest_started`, `quest_completed`, `story_flag_set`
- **Das kannst du ändern:** die Regeln mit den [Events](02-events.md); Waren, Trainer und Quests in den Daten
- **Alle Details:** [Geschichte und Orte](../reference/05-story-places.md)

## Läden

Ein Gebäude nennt seinen Laden (`"shop": "marlow_mart"`), und der Laden sagt, was er verkauft:

```json
{
  "id": "marlow_mart",
  "nameKey": "shop.name.marlow_mart",
  "stock": [
    { "item": "potion" },
    { "item": "ether", "price": 1500 }
  ]
}
```

```cpp
auto& shops = game->shops();
if (auto laden = shops.shopHere(player)) {
    for (const auto& eintrag : laden->get().stock) {
        /* eintrag.itemId, eintrag.price */
    }
    const pokelib::TradeResult ergebnis = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` und `sell` antworten `Ok` oder mit dem Grund für das Nein: `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `canBuy`, `canSell` und `sellPrice` dienen dem Menü. Verkauft wird zu `sellPercent` des Preises (50 %).

## Pokémon-Center und PC

Ein Gebäude bietet Dienste an: `"services": ["heal", "pc"]`.

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // vom Team in den PC
    center.withdraw(player, 0, 0);   // Box, Feld
}
```

Wer hier geheilt wird, merkt sich dieses Center für den Fall einer Niederlage.

### Den PC öffnen und die Boxen durchblättern

Für das PC-Menü musst du das Modell nicht anfassen: Der Service hat die Operationen schon.

```cpp
center.openPc(player);   // Event pc_opened: wählt die Box mit Platz
const std::size_t box = center.currentBox(player);   // welche Box offen ist
for (const pokelib::PcSlotView& feld : center.boxContents(player, box))
    std::cout << feld.slot << ": " << feld.nickname << " (" << feld.speciesId
              << ") Lv." << feld.level << '\n';
center.selectBox(player, 2);       // wechselt die Box (std::out_of_range, wenn es sie nicht gibt)
center.withdraw(player, box, 0);   // holt das Feld 0 heraus
```

`openPc` wählt die aktuelle Box, wenn sie Platz hat, sonst die erste danach, die welchen hat (reihum, am Anfang weitermachend). Wenn du ein anderes Kriterium willst, ersetze das Event `pc_opened`.

### Die Items im PC

Wenn du ein Item aufhebst und der Beutel voll ist, geht es nicht verloren: Es kommt in das **Item-Lager des PCs** (`player.pcItems()`, ein `Bag`, der mit dem Spielstand gespeichert wird).

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // in den Beutel
    case pokelib::ItemDestination::Pc:
        break;   // Beutel voll: in den PC
    case pokelib::ItemDestination::None:
        break;   // passt nirgends hinein
}

if (player.pcItems().count("potion") > 0) {
    /* zeige es im PC-Menü */
}
```

Um ein Item wieder in den Beutel zu holen, benutze die Methoden von `Bag` (`pcItems().remove`, `bag().add`).

## Story-Flags

Ein Flag ist ein „ist passiert ja/nein“, das mit dem Spielstand gespeichert wird. Zuerst werden sie in `flags` von `world.json` deklariert, dann:

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
```

Ihre Stärke liegt in den Daten: `requires` sperrt Türen, Ausgänge, Trainer, Events und Quests, bis die Bedingungen gelten. `!` bedeutet „noch nicht“.

```json
{
  "building": "marlow_hall",
  "x": 22,
  "y": 3,
  "requires": ["beat_flint"]
}
{
  "x": 0,
  "y": 15,
  "toMap": "route_1",
  "toX": 46,
  "toY": 8,
  "requires": ["has_starter", "!met_rival"]
}
```

Die Bibliothek erzeugt einige von selbst, in jedem `requires` verwendbar: `defeated:<trainer>`, `event:<event>`, `descriptive:<szene>`.

## Personen und Gegenstände am Boden

In einer Kartendatei:

```json
"talkers": [
  {
    "id": "hiker",
    "text": "talk.route_1.hiker",
    "x": 4,
    "y": 8,
    "setsFlags": []
  }
],
"pickups": [
  {
    "id": "potion_1",
    "item": "potion",
    "quantity": 1,
    "x": 2,
    "y": 2
  }
]
```

Wenn der Spieler „Aktion“ drückt:

```cpp
const auto gefunden = game->interactions().interact(player);

switch (gefunden.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(gefunden.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // ist schon im Beutel
    case pokelib::InteractionKind::PickupToPc:
        break;   // Beutel voll: ist im PC gelandet
    case pokelib::InteractionKind::PickupBagFull:
        break;   // Beutel voll, bleibt liegen
    case pokelib::InteractionKind::Event:
        game->events().run(player, gefunden.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
```

## Trainer auf der Karte

```json
"trainers": [
  {
    "trainer": "leader_flint",
    "x": 8,
    "y": 3,
    "facing": "down",
    "sight": 6,
    "setsFlags": ["beat_flint"],
    "badge": "boulder"
  }
]
```

Der Trainer schaut vor sich bis zu `sight` Felder weit; Wände und andere Hindernisse versperren die Sicht.

```cpp
auto& herausforderungen = game->trainerEncounters();
if (auto id = herausforderungen.spotter(player)) {   // jemand hat dich gesehen
    const auto ergebnis = herausforderungen.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, ergebnis);
}
```

Wenn du gewinnst, registriert `challenge` den Sieg, setzt die Flags und übergibt den Orden: Die Arena ist geschafft. Der Orden löst `badge_earned` aus, das auch das **Gehorsamslevel** des Spielers erhöht: Der Wert ist `"obedienceLevel"` im JSON des Arenaleiters (zum Beispiel 20 für Flint). Um jemanden durch Ansprechen herauszufordern, benutze `canChallenge(player, id)`. In Spielen mit Einzelbildern benutze [`battleSessions().trainer`](06-battles.md#kämpfe-in-einem-spiel-mit-einzelbildern).

### Arenen und Pokémon-Liga

Die Testwelt in `tests/data/` (nicht `data/`, das keine Spielinhalte hat) hat einen vollständigen Parcours, alles in JSON, das du kopieren und ändern kannst:

| Wo | Was |
|---|---|
| Marlow | Flint (Gestein, `boulder`) und Vera (Psycho, `mind`) |
| Hafenstadt | Marina (Wasser, `cascade`) und Volt (Elektro, `spark`) |
| Aschenburg | Glut (Feuer, `flame`) und Gift (Gift, `toxin`) |
| Grünhain | Flora (Pflanze, `leaf`) und Böe (Flug, `feather`), und die **Pokémon-Liga** |

Eine Arena ist ein Gebäude mit einer Innenkarte und ihrem Arenaleiter, der mit `setsFlags` (`beat_<name>`) und `badge` platziert ist, wie Flint oben. Die Namen der Orden sind Texte unter `badge.<id>`.

Die Liga ist ein Gebäude, das die acht Flags `beat_*` verlangt (`requires` bei seiner Platzierung in `verdant`). Darin ist `league_inside` ein hoher Raum aus fünf Kammern: vier Mitglieder der Top Vier (`elite_nyx`, `elite_brann`, `elite_selene`, `elite_ignis`) und der Champion `champion_aurelio`. Jede Kammer ist durch `exits` verschlossen, die das Flag des Trainers verlangen, der darin steht, man kann also keinem Kampf ausweichen:

```json
"exits": [
  {
    "x": 8,
    "y": 20,
    "toMap": "league_inside",
    "toX": 8,
    "toY": 19,
    "requires": ["beat_nyx"]
  }
]
```

Den Champion zu schlagen setzt `league_champion` und öffnet den letzten Saal, wo ein Event beim Betreten `hall_of_fame` ausführt (den Orden `champion`, 20000 Münzen, das Flag `hall_of_fame`). Ersetze dieses Event, um deine eigene Zeremonie zu machen.

## Events

Ein Event ist „etwas, das passiert“. Man setzt es auf die Karte:

```json
"events": [
  {
    "event": "choose_starter",
    "x": 5,
    "y": 6,
    "trigger": "step",
    "requires": ["!has_starter"]
  },
  {
    "event": "notice_board",
    "x": 9,
    "y": 2,
    "trigger": "interact",
    "once": false
  }
]
```

`step` wird ausgelöst, wenn man darüber läuft, `interact`, wenn man davor Aktion drückt. `once` (normalerweise wahr) lässt es nur einmal passieren.

### Ein Event schreiben

Ein Event ist eine kleine Klasse: eine Id und ein `run`.

```cpp
class StarterWaehlen final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<StarterWaehlen>());   // einmal, beim Start
```

In `run` hast du das ganze Spiel (`c.game`) und den Spieler (`c.player`). Wie man Events schreibt, ersetzt und kombiniert, steht im [Kapitel 2](02-events.md).

```cpp
auto& ereignisse = game->events();
if (auto id = ereignisse.onStep(player))
    ereignisse.run(player, *id);
if (auto id = ereignisse.onInteract(player))
    ereignisse.run(player, *id);
for (const std::string& id : ereignisse.missing()) {
    /* die Karte benutzt es, aber du hast es nicht geschrieben */
}
```

Der anzuzeigende Satz ist der Schlüssel `event.<id>`, den du mit `ereignisse.textKey(id)` bekommst.

### Die fertigen Events

Neben deinen eigenen gibt es die 46 Standard-Events, für Siege, Käufe, Heilungen, Schritte und mehr: Die Liste steht im [Kapitel 2](02-events.md#welche-momente-es-gibt).

## Quests

```json
{
  "id": "first_steps",
  "nameKey": "quest.name.first_steps",
  "objectives": [
    {
      "id": "get_starter",
      "requires": ["has_starter"]
    },
    {
      "id": "beat_flint",
      "requires": ["beat_flint"]
    }
  ],
  "rewards": {
    "money": 500,
    "items": [
      { "item": "potion", "quantity": 3 }
    ]
  }
}
```

Die Ziele sind Flags: Du musst nichts von Hand aktualisieren. Ein `requires` an der Quest entscheidet, wann sie verfügbar ist.

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey, t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // übergibt die Belohnungen
```

`available`, `active` und `completed` füllen das Tagebuch. `advance(player)` startet und schließt von selbst alles ab, was möglich ist, und sagt dir, was passiert ist.

## Szenen, die die Welt anhalten

Für die Einleitung, die Ruhmeshalle, einen Film: ein `IDescriptiveEvent`. Solange es aktiv ist, bewegt sich der Spieler nicht, und **du entscheidest, wann der Code läuft** (zum Beispiel nach einer Überblendung).

```cpp
class Einleitung final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // die Fortsetzung
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("erstes_geschenk");
    }

    void run(pokelib::DescriptiveContext&) override { /* deine Szene */ }
};

auto& szenen = game->descriptiveEvents();
szenen.add(std::make_unique<Einleitung>());
szenen.start(player, "intro");   // prepare(): Welt angehalten
szenen.execute(player);          // run() und finish()
if (szenen.hasNext())
    szenen.startNext(player);
```

Das eingereihte Event (`erstes_geschenk`) muss ebenfalls mit `add` hinzugefügt werden. `frozen()` sagt dir, ob du die Steuerung sperren sollst, `hasRun`, ob die Szene schon gelaufen ist, `cancel()` bricht alles ab.

Beispiele: `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Weiter: [12. Die Spielschleife](12-game-loop.md)
