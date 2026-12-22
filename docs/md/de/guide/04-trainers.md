# 4. Trainer, PC, Pokédex, Tausch und Eier

[Italiano](../../it/guide/04-trainers.md) · [English](../../en/guide/04-trainers.md) · [Français](../../fr/guide/04-trainers.md) · [Español](../../es/guide/04-trainers.md) · [Index](../00-index.md)

Es gibt zwei Arten von Trainern: den `Player` (wer spielt) und den `Npc` (die anderen). Beide haben **Team, Beutel und Geld**.

```cpp
pokelib::Player ich = game->trainerFactory().createPlayer("player", "Rot");
pokelib::Npc rivale = game->trainerFactory().createNpc("rival_blue");   // aus data/trainers/
```

Der Spieler hat zwei Kennungen. `id()` ist der Textschlüssel, den du wählst (hier `"player"`): Er dient für die Pokémon (`ownerId`) und fürs Speichern. `trainerNumber()` ist die **Trainer-ID**: 16 zufällige Dezimalziffern, die erzeugt werden, wenn der `Player` angelegt wird, und in die Spielstanddatei geschrieben werden (`trainerNumber`), damit sie sich nicht bei jedem Laden ändern. Ein alter Spielstand ohne das Feld bekommt eine neue; ein Wert, der keine 16 Ziffern hat, lässt `SaveError` auslösen. Die `Npc` haben sie nicht; die Pokémon merken sich Name und Nummer ihres ersten Trainers.

Normalerweise erzeugst du den Spieler nicht so: Du benutzt `game->newGame(...)`, das ihm auch die [Startausstattung](12-game-loop.md#das-neue-spiel) gibt.

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| ein Pokémon geben | `gifts().give(player, pokemon)` |
| den Starter | `gifts().chooseStarter(player, pokemon)` |
| einen Trainer aus den Daten | `trainerFactory().createNpc("rival_blue")` |
| tauschen | `pokemonTrade().trade(a, 0, b, 0)` |
| die Pension benutzen | `breeding().deposit(player, 0)` |

- **Events, die ausgelöst werden:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Das kannst du ändern:** was danach passiert, mit den [Events](02-events.md); Eier in `game.json`
- **Alle Details:** [Services](../reference/02-pokemon-trainers.md), [Modelle](../reference/06-models.md)

## Das Team

```cpp
player.party();                   // bis zu 6 Pokémon
player.swapParty(0, 1);           // ändert die Reihenfolge
player.partyMember(0).heal(10);   // verändert ein Pokémon
player.ableCount();               // wie viele kämpfen können
player.healAll();                 // heilt alle
```

## Dem Spieler ein Pokémon geben

Starter, Fang, Geschenk: Der Aufruf ist immer derselbe.

```cpp
const auto wohin = player.receivePokemon(game->pokemonFactory().create("pidgey", 4));
if (wohin == pokelib::ReceiveDestination::Pc) {
    /* "wurde an den PC geschickt" */
}
if (wohin == pokelib::ReceiveDestination::None) {
    /* kein Platz */
}
```

Es füllt das Team, dann den PC, und trägt die Art im Pokédex ein.

Wenn es ein Moment des Spiels ist (ein Geschenk, der Starter), geh über `gifts()`: Es tut dasselbe und führt das Event aus, sodass du reagieren kannst.

```cpp
game->gifts().give(player, game->pokemonFactory().create("eevee", 10));
// setzt has_starter
game->gifts().chooseStarter(player, game->pokemonFactory().create("squirtle", 5));
```

## Der PC

```cpp
player.depositToPc(1);               // false, wenn es das letzte kampffähige wäre
player.withdrawFromPc(0, 0);         // Box 0, Feld 0
if (auto p = player.pc().at(0, 0)) {
    /* p->get() ist das Pokémon in diesem Feld */
}
```

Im PC liegen auch Items (`player.pcItems()`). Anzahl und Größe der Boxen stehen in den Daten. Wenn der PC nur in den Centern funktionieren soll, benutze den [Center-Service](11-places-and-people.md#pokémon-center-und-pc).

## Der Pokédex

Jede Art ist nicht gesehen, gesehen oder gefangen. Die Kämpfe aktualisieren ihn von selbst.

```cpp
player.pokedex().markSeen("mew");   // zum Beispiel nach einem Film
player.pokedex().caughtCount();
for (const auto& eintrag : player.pokedex().entries()) {
    /* dexNumber, speciesId, status */
}
```

Der Eintrag einer Art (Größe, Gewicht, Fähigkeiten, Geschlecht, Eigruppen, Fang und Beschreibung) wird aus den Daten gelesen, ohne weitere Services:

```cpp
const auto& art = context.data().species("bulbasaur");
art.heightDm;      // Dezimeter: 7 = 0,7 m
art.weightHg;      // Hektogramm: 69 = 6,9 kg
art.abilities;     // Ids; der Name ist ability.<id>
art.malePercent;   // leer = geschlechtslos
art.eggGroups;     // Ids; der Name ist egg_group.<id>
art.catchRate;
context.localization().text("species_description." + art.id);
```

## Geld, Orden und Schritte

```cpp
player.addMoney(500);
if (player.spendMoney(200)) {
    /* bezahlt */
}
player.addBadge("boulder");
player.hasBadge("boulder");
```

## Die NPC-Trainer

Sie stehen in den Daten. Ein `Npc` sagt dir auch, wie du ihn präsentierst:

```cpp
auto& text = game->localization();
text.text(rival.nameKey());   // der Name
rival.trainerClass();         // die Klasse, um das Sprite zu wählen
if (auto zeile = rival.dialogueKey("intro"))
    text.text(*zeile);
```

Wie du sie auf die Karte setzt und dich herausfordern lässt, siehst du im [Kapitel 11](11-places-and-people.md#trainer-auf-der-karte).

## Tausch

Der Tausch findet zwischen zwei Spielern statt (zwei Spielständen oder einem NPC, den du als `Player` gebaut hast).

```cpp
pokelib::Player freund = game->trainerFactory().createPlayer("freund", "Grün");
freund.receivePokemon(game->pokemonFactory().create("kadabra", 20));

auto& tausch = game->pokemonTrade();
if (tausch.canTrade(player, 0, freund, 0)) {
    const auto ergebnis = tausch.trade(player, 0, freund, 0);
    if (ergebnis.firstEvolvedInto) {
        /* das Pokémon, das player erhalten hat, hat sich entwickelt */
    }
}
```

Das Pokémon merkt sich seinen ersten Trainer: `originalTrainerId()` (den Textschlüssel), `originalTrainerName()` (den Namen) und `originalTrainerNumber()` (die 16-stellige Trainer-ID, leer bei den `Npc`), und die Entwicklungen durch Tausch greifen hier. Die Daten von einer Maschine zur anderen zu bringen (Netzwerk, Datei) ist deine Aufgabe.

## Pension und Eier

Du bestimmst, wo die Pension steht; die Bibliothek verwaltet, was darin geschieht.

```cpp
auto& pension = game->breeding();
pension.deposit(player, 0);   // gibt das erste Pokémon ab (höchstens zwei)
pension.deposit(player, 0);
pension.step(player, 1);   // lässt die Pension einen Schritt voranschreiten
if (pension.hasEgg(player))
    pension.collectEgg(player);

for (std::size_t i : pension.stepEggs(player, 1)) {
    /* das Ei an Platz i ist geschlüpft */
}
pension.withdraw(player, 0);
```

- Zwei Pokémon bekommen Eier, wenn sie männlich und weiblich sind und eine Eigruppe gemeinsam haben (`compatible`).
- Das Junge ist die erste Entwicklungsstufe der Mutter und erbt einige IVs.
- Ein Ei (`isEgg()`) kämpft nicht und wird nicht geheilt.
- Wahrscheinlichkeiten und nötige Schritte werden in `config/game.json` eingestellt.

Wenn du den Spieler mit [`exploration().step`](12-game-loop.md) bewegst, schreiten Pension und Eier schon von selbst voran (Event `step_taken`): Rufe **nicht** zusätzlich `step` und `stepEggs` auf, du würdest jeden Schritt doppelt zählen.

Beispiele: `trainer_factory_example`, `trade_example`, `breeding_example`.

Weiter: [5. Items](05-items.md)
