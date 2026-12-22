# 5. Storia e posti

[← Reference](00-index.md)

Capitolo della guida: [Persone, posti e storia](../guide/11-places-and-people.md).

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [StoryService: `story`](#storyservice-story) | I flag della storia |
| [QuestService: `quests`](#questservice-quests) | Missioni e premi |
| [EventService: `events`](#eventservice-events) | Registra, sostituisce ed esegue eventi |
| [DescriptiveEventService: `descriptive_events`](#descriptiveeventservice-descriptive_events) | Scene che fermano il mondo |
| [ShopService: `shops`](#shopservice-shops) | Comprare e vendere |
| [CenterService: `center`](#centerservice-center) | Centro Pokémon e PC |
| [DefeatService: `defeat`](#defeatservice-defeat) | Cosa succede se perdi |
| [TrainerEncounterService: `trainer_encounters`](#trainerencounterservice-trainer_encounters) | Gli allenatori sulla mappa |

## StoryService: `story`

### Metodi

| Metodo | Fa |
|---|---|
| `has`, `set`, `clear` | un flag |
| `satisfied(player, requisiti)` | tutti veri; `!flag` significa "non ancora" |
| `defeated_flag(idAllenatore)` | il nome del flag di vittoria |

`set` e `clear` accettano solo flag dichiarati in `config/world.json`. Un flag nuovo esegue `story_flag_set`.

### Esempio

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "Sei il campione\n"
```

### Cosa puoi farci

Strade bloccate, porte chiuse, dialoghi che cambiano.

### Sostituire

No.

### Usato dalla libreria da

Mondo, interazioni, eventi, quest, allenatori.

## QuestService: `quests`

### Metodi

| Metodo | Fa |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | gli obiettivi e se sono fatti |
| `start`, `complete` | a mano: controllano, poi fanno partire l'evento |
| `mark_started`, `grant_rewards` | azioni pure, usate dagli eventi `quest_started` e `quest_completed`: segnano la quest e consegnano i premi (soldi, strumenti, flag) |
| `available`, `active`, `completed` | elenchi |
| `advance(player)` | avvia e completa tutto il possibile |

Esegue `quest_started` e `quest_completed`. Un premio che non sta nello zaino finisce in `not_given`.

### Esempio

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### Cosa puoi farci

Diario delle missioni, notifiche. Senza `advance` puoi farle accettare a mano da un NPC.

### Sostituire

Le quest stanno in `quests/*.json`. `complete` controlla che si possa, poi i premi li consegna l'evento `quest_completed`: sostituiscilo per premi diversi. Se lo sostituisci e vuoi tenere i premi standard, chiama `quests.grant_rewards(player, id)`: consegna i premi e imposta il flag `quest:<id>:completed`.

### Usato dalla libreria da

Nessuno. Un involucro basta.

## EventService: `events`

### Metodi

| Metodo | Fa |
|---|---|
| `add(evento)` | registra; errore se l'id c'è già |
| `replace(evento)` | registra o sostituisce |
| `has`, `missing()` | `missing` elenca gli eventi usati dalle mappe e non registrati |
| `run(player, id, soggetto, indice)` o `run(player, id, EventPayload)` | esegue; errore se l'id non esiste |
| `on_step`, `on_interact` | quale evento di mappa scatta |
| `has_run`, `text_key` | se è già successo, e la chiave del testo |
| `add_observer(funzione)`, `remove_observer(voce)` | ascolta **ogni** evento, anche quelli vuoti. La funzione riceve un `EventNotice` (`id`, `subject`, `index`, `amount`) e il giocatore, **dopo** che l'evento ha fatto la sua parte. Gira sul thread che ha lanciato l'evento |

### Sostituire

**Sostituire un evento:** `replace`. Vedi [eventi](07-events.md).

```python
for id in game.events.missing():
    print(f"Manca l'evento {id}")
```

### Usato dalla libreria da

Quasi tutti i servizi. Il servizio non si sostituisce, i singoli eventi sì.

## DescriptiveEventService: `descriptive_events`

Scene che fermano il mondo, in due tempi.

### Metodi

| Metodo | Fa |
|---|---|
| `add(scena)` | registra; non si può sostituire |
| `start(player, id)` | chiama `prepare` |
| `execute(player)` | chiama `run` poi `finish` |
| `then(id)`, `has_next`, `start_next` | catena di scene |
| `cancel()` | annulla tutto |
| `active`, `phase`, `frozen`, `has_run` | stato |

### Esempio

```python
class Intro(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def run(self, context):
        context.player.add_money(100)
```

```python
game.descriptive_events.add(Intro())
game.descriptive_events.start(player, "intro")
game.descriptive_events.execute(player)
```

Tra `start` ed `execute` il mondo è fermo: mostri la scena con calma.

### Usato dalla libreria da

`world`, per bloccare il movimento.

## ShopService: `shops`

### Metodi

| Metodo | Fa |
|---|---|
| `shop_here(player)` | il negozio dell'edificio in cui sei |
| `sell_price(strumento)` | prezzo di vendita |
| `can_buy`, `buy`, `can_sell`, `sell` | restituiscono un `TradeResult` |
| `settle_purchase`, `settle_sale` | azioni pure: muovono soldi e strumenti, senza controlli né eventi |

`buy` e `sell` controllano, poi lo scambio di soldi e oggetti lo fanno gli eventi `shop_bought` e `shop_sold`, che chiamano `settle_purchase` e `settle_sale`. Quindi un tuo evento può fare «il lavoro standard e poi altro» chiamando proprio quelle.

### Esempio

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("Not enough money")
```

### Sostituire

Merce e prezzi in `shops/*.json`, percentuale di vendita in `config/world.json`. Lo scambio si cambia sostituendo `shop_bought` e `shop_sold`. Per vietare un'azione usa l'[involucro](00-index.md#linvolucro).

Per esempio, metà prezzo il giorno 0 di gioco, salvato in un flag:

```python
class Discount(pokelib.GameEvent):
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
game.events.replace(Discount())
player.set_flag("sale")
```

### Usato dalla libreria da

Nessuno. Un involucro basta.

## CenterService: `center`

Ha **tre livelli** di metodi, come ogni servizio ([spiegazione](../guide/00-concepts.md#3-i-servizi-due-livelli)).

### Metodi

| Livello | Metodi | Fanno |
|---|---|---|
| controlli | `can_heal`, `can_use_pc` | dicono se sei in un edificio con quel servizio |
| punti d'ingresso | `heal`, `open_pc`, `deposit`, `withdraw` | controllano e **fanno partire l'evento** |
| azioni pure | `restore`, `store`, `fetch`, `open_storage`, `select_box` | agiscono, senza controlli né eventi |
| letture | `current_box`, `box_contents` | nessun cambiamento |
| oggetti | `receive_item` | mette uno strumento nello zaino o nel PC |

| Punto d'ingresso | Evento | Azione che esegue |
|---|---|---|
| `heal` | `center_healed` | `restore`: cura la squadra e ricorda il Centro |
| `open_pc` | `pc_opened` | `open_storage`: sceglie il box con posto (quello attuale, poi il successivo) |
| `deposit(player, indiceSquadra)` | `pc_deposit` | `store`: sposta il Pokémon in un box |
| `withdraw(player, box, casella)` | `pc_withdraw` | `fetch`: sposta il Pokémon dal box alla squadra |

`receive_item(player, strumento, quantità)` ritorna un `ItemDestination`: `Bag` (nello zaino), `Pc` (nel deposito `player.pc_items`, perché lo zaino era pieno) oppure `None` (non c'entrava da nessuna parte). È ciò che fa l'evento `item_found`.

Per disegnare il PC: `box_contents(player, box)` dà un `list[PcSlotView]` con `slot`, `species_id`, `nickname` e `level` di ogni casella occupata; `current_box` dice quale box è aperto e `select_box` lo cambia (`IndexError` se non esiste).

### Esempio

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

### Sostituire

`heal`, `deposit` e `withdraw` controllano il posto, poi agisce l'evento. Sostituisci `center_healed` per una cura a pagamento, `pc_deposit` o `pc_withdraw` per regole sul PC, `pc_opened` per scegliere un altro box all'apertura, `item_found` per un altro destino degli oggetti. In `pc_withdraw`, `index` è il box e `amount` la casella. Quali edifici curano si decide in `buildings/*.json`.

### Usato dalla libreria da

Esplorazione (`view().can_heal`) e dall'evento `item_found`.

## DefeatService: `defeat`

`resolve(player, esito)` agisce solo se hai perso. `handle_defeat(player)` agisce sempre. Entrambi eseguono l'evento `defeat` e dicono quanto hai perso e dove sei.

### Esempio

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### Sostituire

Percentuale, massimo e destinazione in `config/world.json`. Per altre regole sostituisci l'evento `defeat`.

### Usato dalla libreria da

Nessuno. Un involucro basta.

## TrainerEncounterService: `trainer_encounters`

### Metodi

| Metodo | Fa |
|---|---|
| `spotter(player)` | chi ti vede |
| `is_active`, `defeated`, `can_challenge` | stato |
| `challenge(player, id, controller, observer)` | lotta, con `trainer_challenged` e `victory` |

### Esempio

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### Sostituire

Posizione, vista, medaglia e flag stanno nella mappa. Per cambiare cosa succede dopo la vittoria sostituisci `victory`.

### Usato dalla libreria da

Esplorazione e sessioni di lotta.
