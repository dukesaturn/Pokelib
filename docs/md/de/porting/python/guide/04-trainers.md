# 4. Trainer, PC, Pokédex, Tausch und Eier

[Italiano](../../../../it/porting/python/guide/04-trainers.md) · [English](../../../../en/porting/python/guide/04-trainers.md) · [Français](../../../../fr/porting/python/guide/04-trainers.md) · [Español](../../../../es/porting/python/guide/04-trainers.md) · [Index](../00-index.md)

Es gibt zwei Arten von Trainern: den `Player` (wer spielt) und den `Npc` (die anderen). Beide haben **Team, Beutel und Geld**.

```python
ich = game.trainer_factory.create_player("player", "Rot")
rivale = game.trainer_factory.create_npc("rival_blue")  # aus data/trainers/
```

Der Spieler hat zwei Kennungen. `id` ist der Textschlüssel, den du wählst (hier `"player"`): Er dient für die Pokémon (`owner_id`) und fürs Speichern. `trainer_number` ist die **Trainer-ID**: 16 zufällige Dezimalziffern, die erzeugt werden, wenn der `Player` angelegt wird, und in die Spielstanddatei geschrieben werden (`trainer_number`), damit sie sich nicht bei jedem Laden ändern. Ein alter Spielstand ohne das Feld bekommt eine neue; ein Wert, der keine 16 Ziffern hat, lässt `SaveError` auslösen. Die `Npc` haben sie nicht; die Pokémon merken sich Name und Nummer ihres ersten Trainers.

Normalerweise erzeugst du den Spieler nicht so: Du benutzt `game.new_game(...)`, das ihm auch die [Startausstattung](12-game-loop.md#das-neue-spiel) gibt.

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| ein Pokémon geben | `gifts.give(player, pokemon)` |
| den Starter | `gifts.choose_starter(player, pokemon)` |
| einen Trainer aus den Daten | `trainer_factory.create_npc("rival_blue")` |
| tauschen | `pokemon_trade.trade(a, 0, b, 0)` |
| die Pension benutzen | `breeding.deposit(player, 0)` |

- **Events, die ausgelöst werden:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Das kannst du ändern:** was danach passiert, mit den [Events](02-events.md); Eier in `game.json`
- **Alle Details:** [Services](../reference/02-pokemon-trainers.md), [Modelle](../reference/06-models.md)

## Das Team

```python
player.party  # bis zu 6 Pokémon
player.swap_party(0, 1)  # ändert die Reihenfolge
player.party_member(0).heal(10)  # verändert ein Pokémon
player.able_count  # wie viele kämpfen können
player.heal_all()  # heilt alle
```

## Dem Spieler ein Pokémon geben

Starter, Fang, Geschenk: Der Aufruf ist immer derselbe.

```python
wohin = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if wohin == pokelib.ReceiveDestination.PC:
    ...  # "wurde an den PC geschickt"
if wohin == pokelib.ReceiveDestination.NONE:
    ...  # kein Platz
```

Es füllt das Team, dann den PC, und trägt die Art im Pokédex ein.

Wenn es ein Moment des Spiels ist (ein Geschenk, der Starter), geh über `gifts`: Es tut dasselbe und führt das Event aus, sodass du reagieren kannst.

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# setzt has_starter
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## Der PC

```python
player.deposit_to_pc(1)  # False, wenn es das letzte kampffähige wäre
player.withdraw_from_pc(0, 0)  # Box 0, Feld 0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() ist das Pokémon in diesem Feld
```

Im PC liegen auch Items (`player.pc_items`). Anzahl und Größe der Boxen stehen in den Daten. Wenn der PC nur in den Centern funktionieren soll, benutze den [Center-Service](11-places-and-people.md#pokémon-center-und-pc).

## Der Pokédex

Jede Art ist nicht gesehen, gesehen oder gefangen. Die Kämpfe aktualisieren ihn von selbst.

```python
player.pokedex.mark_seen("mew")  # zum Beispiel nach einem Film
player.pokedex.caught_count
for eintrag in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

Der Eintrag einer Art (Größe, Gewicht, Fähigkeiten, Geschlecht, Eigruppen, Fang und Beschreibung) wird aus den Daten gelesen, ohne weitere Services:

```python
species = game.data.species("bulbasaur")

species.height_dm       # Dezimeter: 7 = 0,7 m
species.weight_hg       # Hektogramm: 69 = 6,9 kg
species.abilities       # Ids; der Name ist ability.<id>
species.male_percent    # leer = geschlechtslos
species.egg_groups      # Ids; der Name ist egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## Geld, Orden und Schritte

```python
player.add_money(500)
if player.spend_money(200):
    ...  # bezahlt
player.add_badge("boulder")
player.has_badge("boulder")
```

## Die NPC-Trainer

Sie stehen in den Daten. Ein `Npc` sagt dir auch, wie du ihn präsentierst:

```python
text = game.localization
text.text(rivale.name_key)  # der Name
rivale.trainer_class  # die Klasse, um das Sprite zu wählen
zeile = rivale.dialogue_key("intro")
if zeile:
    text.text(zeile)
```

Wie du sie auf die Karte setzt und dich herausfordern lässt, siehst du im [Kapitel 11](11-places-and-people.md#trainer-auf-der-karte).

## Tausch

Der Tausch findet zwischen zwei Spielern statt (zwei Spielständen oder einem NPC, den du als `Player` gebaut hast).

```python
freund = game.trainer_factory.create_player("freund", "Grün")
freund.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

tausch = game.pokemon_trade
if tausch.can_trade(player, 0, freund, 0):
    ergebnis = tausch.trade(player, 0, freund, 0)
    if ergebnis.first_evolved_into:
        ...  # das Pokémon, das player erhalten hat, hat sich entwickelt
```

Das Pokémon merkt sich seinen ersten Trainer: `original_trainer_id` (den Textschlüssel), `original_trainer_name` (den Namen) und `original_trainer_number` (die 16-stellige Trainer-ID, leer bei den `Npc`), und die Entwicklungen durch Tausch greifen hier. Die Daten von einer Maschine zur anderen zu bringen (Netzwerk, Datei) ist deine Aufgabe.

## Pension und Eier

Du bestimmst, wo die Pension steht; die Bibliothek verwaltet, was darin geschieht.

```python
pension = game.breeding
pension.deposit(player, 0)  # gibt das erste Pokémon ab (höchstens zwei)
pension.deposit(player, 0)
pension.step(player, 1)  # lässt die Pension einen Schritt voranschreiten
if pension.has_egg(player):
    pension.collect_egg(player)

for i in pension.step_eggs(player, 1):
    ...  # das Ei an Platz i ist geschlüpft
pension.withdraw(player, 0)
```

- Zwei Pokémon bekommen Eier, wenn sie männlich und weiblich sind und eine Eigruppe gemeinsam haben (`compatible`).
- Das Junge ist die erste Entwicklungsstufe der Mutter und erbt einige IVs.
- Ein Ei (`is_egg`) kämpft nicht und wird nicht geheilt.
- Wahrscheinlichkeiten und nötige Schritte werden in `config/game.json` eingestellt.

Wenn du den Spieler mit [`exploration.step`](12-game-loop.md) bewegst, schreiten Pension und Eier schon von selbst voran (Event `step_taken`): Rufe **nicht** zusätzlich `step` und `step_eggs` auf, du würdest jeden Schritt doppelt zählen.

Beispiele: `trainer_factory_example`, `trade_example`, `breeding_example`.

Weiter: [5. Items](05-items.md)
