# 11. Persone, posti e storia

[English version](../../../../en/porting/python/guide/11-places-and-people.md) · [Indice](../00-index.md)

Qui la mappa prende vita. Tutto si aggancia a mappe ed edifici; il tuo gioco mostra i menu.

## In breve

| Voglio... | Uso |
|---|---|
| comprare | `shops.buy(player, "potion", 3)` |
| curare | `center.heal(player)` |
| sapere chi ti vede | `trainer_encounters.spotter(player)` |
| segnare un fatto | `story.set(player, "has_starter")` |
| gestire le quest | `quests.advance(player)` |
| parlare e raccogliere | `interactions.interact(player)` |

- **Eventi che partono:** `shop_bought`, `center_healed`, `pc_deposit`, `trainer_challenged`, `victory`, `badge_earned`, `quest_started`, `quest_completed`, `story_flag_set`
- **Puoi cambiare:** le regole con gli [eventi](02-events.md); merce, allenatori e quest nei dati
- **Tutti i dettagli:** [storia e posti](../reference/05-story-places.md)

## Negozi

Un edificio indica il suo negozio (`"shop": "marlow_mart"`), e il negozio dice cosa vende:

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

```python
shops = game.shops
shop = shops.shop_here(player)

if shop:
    for voce in shop.stock:
        ...    # voce.itemId, voce.price

    esito = shops.buy(player, "potion", 3)
    shops.sell(player, "potion", 1)
```

`buy` e `sell` rispondono `Ok` oppure il motivo del no: `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `can_buy`, `can_sell` e `sell_price` servono al menu. Si vende a `sell_percent` del prezzo (50%).

## Centro Pokémon e PC

Un edificio offre dei servizi: `"services": ["heal", "pc"]`.

```python
center = game.center
if center.can_heal(player):
    center.heal(player)
if center.can_use_pc(player):
    center.deposit(player, 1)  # dalla squadra al PC
    center.withdraw(player, 0, 0)  # box, casella
```

Chi si cura qui ricorderà questo Centro in caso di sconfitta.

### Aprire il PC e sfogliare i box

Per il menu del PC non serve toccare il modello: il servizio ha già le operazioni.

```python
center.open_pc(player)                  # evento pc_opened: sceglie il box con posto
box = center.current_box(player)        # quale box è aperto

for view in center.box_contents(player, box):
    print(f"{view.slot}: {view.nickname} ({view.species_id}) Lv.{view.level}")

center.select_box(player, 2)            # cambia box (IndexError se non c'è)
center.withdraw(player, box, 0)         # ritira la casella 0
```

`open_pc` sceglie il box attuale se ha posto, altrimenti il primo dopo di lui che ne ha (in giro, tornando all'inizio). Se vuoi un altro criterio, sostituisci l'evento `pc_opened`.

### Gli strumenti nel PC

Quando raccogli uno strumento e lo zaino è pieno non va perso: va nel **deposito strumenti del PC** (`player.pc_items`, un `Bag` che si salva con la partita).

```python
where = center.receive_item(player, "potion", 3)

if where == pokelib.ItemDestination.BAG:
    ...    # nello zaino
elif where == pokelib.ItemDestination.PC:
    ...    # zaino pieno: nel PC
else:
    ...    # non c'entra da nessuna parte

if player.pc_items.count("potion") > 0:
    ...    # mostralo nel menu del PC
```

Per riportare uno strumento nello zaino usa i metodi di `Bag` (`pc_items.remove`, `bag.add`).

## Flag di storia

Un flag è un «è successo sì/no» salvato con la partita. Prima si dichiarano in `flags` di `world.json`, poi:

```python
game.story.set(player, "has_starter")
game.story.has(player, "has_starter")
game.story.clear(player, "has_starter")
```

La loro forza è nei dati: `requires` chiude porte, uscite, allenatori, eventi e quest finché le condizioni non valgono. `!` vuol dire «non ancora».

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

La libreria ne crea alcuni da sola, utilizzabili in ogni `requires`: `defeated:<allenatore>`, `event:<evento>`, `descriptive:<scena>`.

## Persone e oggetti a terra

In un file mappa:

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

Quando il giocatore preme «azione»:

```python
trovato = game.interactions.interact(player)

if trovato.kind == pokelib.InteractionKind.TALK:
    game.localization.text(trovato.text_key)
elif trovato.kind == pokelib.InteractionKind.PICKUP:
    ...    # è già nello zaino
elif trovato.kind == pokelib.InteractionKind.PICKUP_TO_PC:
    ...    # zaino pieno: è finito nel PC
elif trovato.kind == pokelib.InteractionKind.PICKUP_BAG_FULL:
    ...    # zaino pieno, resta lì
elif trovato.kind == pokelib.InteractionKind.EVENT:
    game.events.run(player, trovato.event_id)
else:
    ...
```

## Allenatori sulla mappa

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

L'allenatore guarda davanti a sé fino a `sight` caselle; muri e altri ostacoli coprono la vista.

```python
sfide = game.trainer_encounters
trainer_id = sfide.spotter(player)    # qualcuno ti ha visto

if trainer_id:
    outcome = sfide.challenge(player, trainer_id, controller, observer)
    game.defeat.resolve(player, outcome)
```

Se vinci, `challenge` registra la vittoria, imposta i flag e consegna la medaglia: la palestra è fatta. La medaglia fa partire `badge_earned`, che alza anche il **livello di obbedienza** del giocatore: il valore è `"obedienceLevel"` nel JSON del capopalestra (per esempio 20 per Flint). Per sfidare qualcuno parlandoci, usa `can_challenge(player, id)`. Nei giochi a fotogrammi usa [`battle_sessions.trainer`](06-battles.md#lotte-in-un-gioco-a-fotogrammi).

### Palestre e Lega Pokémon

Il mondo di prova in `tests/data/` (non `data/`, che è senza contenuti di gioco) ha un circuito completo, tutto in JSON che puoi copiare e cambiare:

| Dove | Cosa |
|---|---|
| Marlow | Flint (roccia, `boulder`) e Vera (psico, `mind`) |
| Città del Porto | Marina (acqua, `cascade`) e Volt (elettro, `spark`) |
| Cinderburgo | Brace (fuoco, `flame`) e Veleno (veleno, `toxin`) |
| Verdalia | Flora (erba, `leaf`) e Raffica (volante, `feather`), e la **Lega Pokémon** |

Una palestra è un edificio con una mappa interna e il suo capopalestra piazzato con `sets_flags` (`beat_<nome>`) e `badge`, come Flint qui sopra. I nomi delle medaglie sono testi sotto `badge.<id>`.

La Lega è un edificio che richiede gli otto flag `beat_*` (`requires` sul suo posizionamento in `verdant`). Dentro, `league_inside` è una stanza alta fatta di cinque camere: quattro membri della Superquattro (`elite_nyx`, `elite_brann`, `elite_selene`, `elite_ignis`) e il campione `champion_aurelio`. Ogni camera è chiusa da `exits` che richiedono il flag dell'allenatore che ci sta dentro, quindi non si può evitare uno scontro:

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

Battere il campione imposta `league_champion` e apre l'ultima sala, dove un evento al passo esegue `hall_of_fame` (la medaglia `champion`, 20000 monete, il flag `hall_of_fame`). Sostituisci quell'evento per fare la tua cerimonia.

## Eventi

Un evento è «qualcosa che succede». Si mette sulla mappa:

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

`step` scatta camminandoci sopra, `interact` premendo azione davanti. `once` (normalmente vero) lo fa succedere una volta sola.

### Scrivere un evento

Un evento è una piccola classe: un id e un `run`.

```python
class ScegliStarter(pokelib.GameEvent):
    def id(self):
        return "choose_starter"

    def run(self, context):
        context.player.receive_pokemon(context.game.pokemon_factory.create("charmander", 5))
        context.game.story.set(context.player, "has_starter")


# una volta, all'avvio
game.events.add(ScegliStarter())
```

Dentro `run` hai tutto il gioco (`c.game`) e il giocatore (`c.player`). Come si scrivono, sostituiscono e combinano gli eventi è spiegato nel [capitolo 2](02-events.md).

```python
events = game.events

event_id = events.on_step(player)

if event_id:
    events.run(player, event_id)

event_id = events.on_interact(player)

if event_id:
    events.run(player, event_id)

for event_id in events.missing():
    ...    # la mappa lo usa ma non l'hai scritto
```

La frase da mostrare è la chiave `event.<id>`, che ottieni con `eventi.text_key(id)`.

### Gli eventi già pronti

Oltre ai tuoi ci sono i 46 standard, per vittorie, acquisti, cure, passi e altro: l'elenco è nel [capitolo 2](02-events.md#quali-momenti-esistono).

## Quest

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

I traguardi sono flag: non devi aggiornare nulla a mano. Un `requires` sulla quest decide quando è disponibile.

```python
quests = game.quests
quests.start(player, "first_steps")

for objective in quests.objectives(player, "first_steps"):
    ...    # t.textKey, t.done

if quests.status(player, "first_steps") == pokelib.QuestStatus.COMPLETABLE:
    quests.complete(player, "first_steps")    # consegna i premi
```

`available`, `active` e `completed` riempiono il diario. `advance(player)` fa partire e completa da sola tutto ciò che può, e ti dice cosa è successo.

## Scene che fermano il mondo

Per l'introduzione, la Sala d'Onore, un filmato: un `DescriptiveEvent`. Finché è attivo il giocatore non si muove, e **decidi tu quando far girare il codice** (dopo una dissolvenza, per esempio).

```python
class Introduzione(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def prepare(self, context):
        # il seguito
        context.events.then("primo_regalo")

    def run(self, context):
        ...    # la tua scena


scene = game.descriptive_events
scene.add(Introduzione())

scene.start(player, "intro")    # prepare(): mondo fermo
scene.execute(player)           # run() e finish()

if scene.has_next():
    scene.start_next(player)
```

L'evento accodato (`primo_regalo`) va aggiunto anche lui con `add`. `frozen` ti dice se bloccare i comandi, `has_run` se la scena c'è già stata, `cancel()` annulla tutto.

Esempi: `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Avanti: [12. Il ciclo di gioco](12-game-loop.md)
