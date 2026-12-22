# 5. Geschichte und Orte

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Personen, Orte und Geschichte](../guide/11-places-and-people.md).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [StoryService: `story`](#storyservice-story) | Die Flags der Geschichte |
| [QuestService: `quests`](#questservice-quests) | Aufträge und Belohnungen |
| [EventService: `events`](#eventservice-events) | Registriert, ersetzt und führt Events aus |
| [DescriptiveEventService: `descriptive_events`](#descriptiveeventservice-descriptive_events) | Szenen, die die Welt anhalten |
| [ShopService: `shops`](#shopservice-shops) | Kaufen und verkaufen |
| [CenterService: `center`](#centerservice-center) | Pokémon-Center und PC |
| [DefeatService: `defeat`](#defeatservice-defeat) | Was passiert, wenn du verlierst |
| [TrainerEncounterService: `trainer_encounters`](#trainerencounterservice-trainer_encounters) | Die Trainer auf der Karte |

## StoryService: `story`

### Methoden

| Methode | Tut |
|---|---|
| `has`, `set`, `clear` | ein Flag |
| `satisfied(player, voraussetzungen)` | alle wahr; `!flag` bedeutet „noch nicht“ |
| `defeated_flag(trainerId)` | der Name des Siegflags |

`set` und `clear` akzeptieren nur Flags, die in `config/world.json` deklariert sind. Ein neues Flag führt `story_flag_set` aus.

### Beispiel

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "Du bist der Champion\n"
```

### Was du damit tun kannst

Gesperrte Wege, verschlossene Türen, Dialoge, die sich ändern.

### Ersetzen

Nein.

### Von der Bibliothek benutzt in

Welt, Interaktionen, Events, Quests, Trainer.

## QuestService: `quests`

### Methoden

| Methode | Tut |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | die Ziele und ob sie erledigt sind |
| `start`, `complete` | von Hand: prüfen, dann das Event auslösen |
| `mark_started`, `grant_rewards` | reine Aktionen, benutzt von den Events `quest_started` und `quest_completed`: markieren die Quest und übergeben die Belohnungen (Geld, Items, Flags) |
| `available`, `active`, `completed` | Listen |
| `advance(player)` | startet und schließt alles ab, was möglich ist |

Er führt `quest_started` und `quest_completed` aus. Eine Belohnung, die nicht in den Beutel passt, landet in `not_given`.

### Beispiel

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### Was du damit tun kannst

Questlog, Benachrichtigungen. Ohne `advance` kannst du sie von Hand von einem NPC annehmen lassen.

### Ersetzen

Die Quests stehen in `quests/*.json`. `complete` prüft, ob es möglich ist, dann übergibt das Event `quest_completed` die Belohnungen: Ersetze es für andere Belohnungen. Wenn du es ersetzt und die Standardbelohnungen behalten willst, rufe `quests.grant_rewards(player, id)` auf: Es übergibt die Belohnungen und setzt das Flag `quest:<id>:completed`.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## EventService: `events`

### Methoden

| Methode | Tut |
|---|---|
| `add(event)` | registriert; Fehler, wenn die Id schon existiert |
| `replace(event)` | registriert oder ersetzt |
| `has`, `missing()` | `missing` listet die Events auf, die die Karten benutzen und die nicht registriert sind |
| `run(player, id, subjekt, index)` oder `run(player, id, EventPayload)` | führt aus; Fehler, wenn die Id nicht existiert |
| `on_step`, `on_interact` | welches Karten-Event ausgelöst wird |
| `has_run`, `text_key` | ob es schon passiert ist, und der Textschlüssel |
| `add_observer(funktion)`, `remove_observer(eintrag)` | hört **jedes** Event ab, auch die leeren. Die Funktion bekommt eine `EventNotice` (`id`, `subject`, `index`, `amount`) und den Spieler, **nachdem** das Event seinen Teil getan hat. Sie läuft auf dem Thread, der das Event ausgelöst hat |

### Ersetzen

**Ein Event ersetzen:** `replace`. Siehe [Events](07-events.md).

```python
for id in game.events.missing():
    print(f"Das Event {id} fehlt")
```

### Von der Bibliothek benutzt in

Fast allen Services. Der Service wird nicht ersetzt, die einzelnen Events schon.

## DescriptiveEventService: `descriptive_events`

Szenen, die die Welt anhalten, in zwei Schritten.

### Methoden

| Methode | Tut |
|---|---|
| `add(szene)` | registriert; lässt sich nicht ersetzen |
| `start(player, id)` | ruft `prepare` auf |
| `execute(player)` | ruft `run` und dann `finish` auf |
| `then(id)`, `has_next`, `start_next` | Kette von Szenen |
| `cancel()` | bricht alles ab |
| `active`, `phase`, `frozen`, `has_run` | Zustand |

### Beispiel

```python
class Einleitung(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def run(self, context):
        context.player.add_money(100)
```

```python
game.descriptive_events.add(Einleitung())
game.descriptive_events.start(player, "intro")
game.descriptive_events.execute(player)
```

Zwischen `start` und `execute` steht die Welt still: Du zeigst die Szene in Ruhe.

### Von der Bibliothek benutzt in

`world`, um die Bewegung zu sperren.

## ShopService: `shops`

### Methoden

| Methode | Tut |
|---|---|
| `shop_here(player)` | der Laden des Gebäudes, in dem du bist |
| `sell_price(item)` | Verkaufspreis |
| `can_buy`, `buy`, `can_sell`, `sell` | geben ein `TradeResult` zurück |
| `settle_purchase`, `settle_sale` | reine Aktionen: bewegen Geld und Items, ohne Prüfungen und Events |

`buy` und `sell` prüfen, dann übernehmen die Events `shop_bought` und `shop_sold` den Austausch von Geld und Gegenständen, indem sie `settle_purchase` und `settle_sale` aufrufen. Ein eigenes Event kann also „die Standardarbeit und dann etwas anderes“ tun, indem es genau diese aufruft.

### Beispiel

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("Not enough money")
```

### Ersetzen

Ware und Preise in `shops/*.json`, Verkaufsprozentsatz in `config/world.json`. Den Austausch änderst du, indem du `shop_bought` und `shop_sold` ersetzt. Um eine Aktion zu verbieten, benutze die [Hülle](00-index.md#die-hülle).

Zum Beispiel halber Preis, gespeichert in einem Flag:

```python
class Rabatt(pokelib.GameEvent):
    def id(self):
        return "shop_bought"

    def run(self, context):
        shop = context.game.shops.shop_here(context.player)

        if not shop:
            return

        for entry in shop.stock:
            if entry.item_id == context.subject:
                price = entry.price * context.amount

                if context.player.has_flag("sale"):
                    price //= 2

                context.player.spend_money(price)
                context.player.bag.add(context.subject, context.amount)
```

```python
game.events.replace(Rabatt())
player.set_flag("sale")
```

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## CenterService: `center`

Er hat **drei Ebenen** von Methoden, wie jeder Service ([Erklärung](../guide/00-concepts.md#3-die-services-zwei-ebenen)).

### Methoden

| Ebene | Methoden | Tun |
|---|---|---|
| Prüfungen | `can_heal`, `can_use_pc` | sagen, ob du in einem Gebäude mit diesem Service bist |
| Einstiegspunkte | `heal`, `open_pc`, `deposit`, `withdraw` | prüfen und **lösen das Event aus** |
| reine Aktionen | `restore`, `store`, `fetch`, `open_storage`, `select_box` | handeln, ohne Prüfungen und Events |
| Lesen | `current_box`, `box_contents` | keine Änderung |
| Gegenstände | `receive_item` | legt ein Item in den Beutel oder in den PC |

| Einstiegspunkt | Event | Aktion, die es ausführt |
|---|---|---|
| `heal` | `center_healed` | `restore`: heilt das Team und merkt sich das Center |
| `open_pc` | `pc_opened` | `open_storage`: wählt die Box mit Platz (die aktuelle, dann die nächste) |
| `deposit(player, teamIndex)` | `pc_deposit` | `store`: verschiebt das Pokémon in eine Box |
| `withdraw(player, box, feld)` | `pc_withdraw` | `fetch`: verschiebt das Pokémon aus der Box ins Team |

`receive_item(player, item, menge)` gibt eine `ItemDestination` zurück: `Bag` (in den Beutel), `Pc` (in das Lager `player.pc_items`, weil der Beutel voll war) oder `None` (passte nirgends hinein). Genau das tut das Event `item_found`.

Um den PC zu zeichnen: `box_contents(player, box)` liefert eine `list[PcSlotView]` mit `slot`, `species_id`, `nickname` und `level` jedes belegten Felds; `current_box` sagt, welche Box offen ist, und `select_box` wechselt sie (`IndexError`, wenn sie nicht existiert).

### Beispiel

```python
if game.center.can_heal(player):
    game.center.heal(player)
if game.center.can_use_pc(player):
    game.center.open_pc(player)
    box = game.center.current_box(player)
    for slot in game.center.box_contents(player, box):
        print(f"{slot.slot}: {slot.nickname} Lv.{slot.level}")
    game.center.withdraw(player, box, 0)
```

### Ersetzen

`heal`, `deposit` und `withdraw` prüfen den Platz, dann handelt das Event. Ersetze `center_healed` für eine kostenpflichtige Heilung, `pc_deposit` oder `pc_withdraw` für Regeln am PC, `pc_opened`, um beim Öffnen eine andere Box zu wählen, `item_found` für ein anderes Schicksal der Gegenstände. In `pc_withdraw` ist `index` die Box und `amount` das Feld. Welche Gebäude heilen, entscheidest du in `buildings/*.json`.

### Von der Bibliothek benutzt in

Erkundung (`view().can_heal`) und dem Event `item_found`.

## DefeatService: `defeat`

`resolve(player, ergebnis)` wirkt nur, wenn du verloren hast. `handle_defeat(player)` wirkt immer. Beide führen das Event `defeat` aus und sagen, wie viel du verloren hast und wo du bist.

### Beispiel

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### Ersetzen

Prozentsatz, Maximum und Ziel in `config/world.json`. Für andere Regeln ersetze das Event `defeat`.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## TrainerEncounterService: `trainer_encounters`

### Methoden

| Methode | Tut |
|---|---|
| `spotter(player)` | wer dich sieht |
| `is_active`, `defeated`, `can_challenge` | Zustand |
| `challenge(player, id, controller, observer)` | Kampf, mit `trainer_challenged` und `victory` |

### Beispiel

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### Ersetzen

Position, Sicht, Orden und Flags stehen in der Karte. Um zu ändern, was nach dem Sieg passiert, ersetze `victory`.

### Von der Bibliothek benutzt in

Erkundung und Kampfsitzungen.
