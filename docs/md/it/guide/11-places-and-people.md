# 11. Persone, posti e storia

[English version](../../en/guide/11-places-and-people.md) · [Indice](../00-index.md)

Qui la mappa prende vita. Tutto si aggancia a mappe ed edifici; il tuo gioco mostra i menu.

## In breve

| Voglio... | Uso |
|---|---|
| comprare | `shops().buy(player, "potion", 3)` |
| curare | `center().heal(player)` |
| sapere chi ti vede | `trainerEncounters().spotter(player)` |
| segnare un fatto | `story().set(player, "has_starter")` |
| gestire le quest | `quests().advance(player)` |
| parlare e raccogliere | `interactions().interact(player)` |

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

```cpp
auto& shops = game->shops();
if (auto negozio = shops.shopHere(player)) {
    for (const auto& voce : negozio->get().stock) {
        /* voce.itemId, voce.price */
    }
    const pokelib::TradeResult esito = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` e `sell` rispondono `Ok` oppure il motivo del no: `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `canBuy`, `canSell` e `sellPrice` servono al menu. Si vende a `sellPercent` del prezzo (50%).

## Centro Pokémon e PC

Un edificio offre dei servizi: `"services": ["heal", "pc"]`.

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // dalla squadra al PC
    center.withdraw(player, 0, 0);   // box, casella
}
```

Chi si cura qui ricorderà questo Centro in caso di sconfitta.

### Aprire il PC e sfogliare i box

Per il menu del PC non serve toccare il modello: il servizio ha già le operazioni.

```cpp
center.openPc(player);   // evento pc_opened: sceglie il box con posto
const std::size_t box = center.currentBox(player);   // quale box è aperto
for (const pokelib::PcSlotView& casella : center.boxContents(player, box))
    std::cout << casella.slot << ": " << casella.nickname << " (" << casella.speciesId
              << ") Lv." << casella.level << '\n';
center.selectBox(player, 2);       // cambia box (std::out_of_range se non c'è)
center.withdraw(player, box, 0);   // ritira la casella 0
```

`openPc` sceglie il box attuale se ha posto, altrimenti il primo dopo di lui che ne ha (in giro, tornando all'inizio). Se vuoi un altro criterio, sostituisci l'evento `pc_opened`.

### Gli strumenti nel PC

Quando raccogli uno strumento e lo zaino è pieno non va perso: va nel **deposito strumenti del PC** (`player.pcItems()`, un `Bag` che si salva con la partita).

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // nello zaino
    case pokelib::ItemDestination::Pc:
        break;   // zaino pieno: nel PC
    case pokelib::ItemDestination::None:
        break;   // non c'entra da nessuna parte
}

if (player.pcItems().count("potion") > 0) {
    /* mostralo nel menu del PC */
}
```

Per riportare uno strumento nello zaino usa i metodi di `Bag` (`pcItems().remove`, `bag().add`).

## Flag di storia

Un flag è un «è successo sì/no» salvato con la partita. Prima si dichiarano in `flags` di `world.json`, poi:

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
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

```cpp
const auto trovato = game->interactions().interact(player);

switch (trovato.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(trovato.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // è già nello zaino
    case pokelib::InteractionKind::PickupToPc:
        break;   // zaino pieno: è finito nel PC
    case pokelib::InteractionKind::PickupBagFull:
        break;   // zaino pieno, resta lì
    case pokelib::InteractionKind::Event:
        game->events().run(player, trovato.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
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

```cpp
auto& sfide = game->trainerEncounters();
if (auto id = sfide.spotter(player)) {   // qualcuno ti ha visto
    const auto esito = sfide.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, esito);
}
```

Se vinci, `challenge` registra la vittoria, imposta i flag e consegna la medaglia: la palestra è fatta. La medaglia fa partire `badge_earned`, che alza anche il **livello di obbedienza** del giocatore: il valore è `"obedienceLevel"` nel JSON del capopalestra (per esempio 20 per Flint). Per sfidare qualcuno parlandoci, usa `canChallenge(player, id)`. Nei giochi a fotogrammi usa [`battleSessions().trainer`](06-battles.md#lotte-in-un-gioco-a-fotogrammi).

### Palestre e Lega Pokémon

Il mondo di prova in `tests/data/` (non `data/`, che è senza contenuti di gioco) ha un circuito completo, tutto in JSON che puoi copiare e cambiare:

| Dove | Cosa |
|---|---|
| Marlow | Flint (roccia, `boulder`) e Vera (psico, `mind`) |
| Città del Porto | Marina (acqua, `cascade`) e Volt (elettro, `spark`) |
| Cinderburgo | Brace (fuoco, `flame`) e Veleno (veleno, `toxin`) |
| Verdalia | Flora (erba, `leaf`) e Raffica (volante, `feather`), e la **Lega Pokémon** |

Una palestra è un edificio con una mappa interna e il suo capopalestra piazzato con `setsFlags` (`beat_<nome>`) e `badge`, come Flint qui sopra. I nomi delle medaglie sono testi sotto `badge.<id>`.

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

```cpp
class ScegliStarter final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<ScegliStarter>());   // una volta, all'avvio
```

Dentro `run` hai tutto il gioco (`c.game`) e il giocatore (`c.player`). Come si scrivono, sostituiscono e combinano gli eventi è spiegato nel [capitolo 2](02-events.md).

```cpp
auto& eventi = game->events();
if (auto id = eventi.onStep(player))
    eventi.run(player, *id);
if (auto id = eventi.onInteract(player))
    eventi.run(player, *id);
for (const std::string& id : eventi.missing()) {
    /* la mappa lo usa ma non l'hai scritto */
}
```

La frase da mostrare è la chiave `event.<id>`, che ottieni con `eventi.textKey(id)`.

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

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey, t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // consegna i premi
```

`available`, `active` e `completed` riempiono il diario. `advance(player)` fa partire e completa da sola tutto ciò che può, e ti dice cosa è successo.

## Scene che fermano il mondo

Per l'introduzione, la Sala d'Onore, un filmato: un `IDescriptiveEvent`. Finché è attivo il giocatore non si muove, e **decidi tu quando far girare il codice** (dopo una dissolvenza, per esempio).

```cpp
class Introduzione final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // il seguito
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("primo_regalo");
    }

    void run(pokelib::DescriptiveContext&) override { /* la tua scena */ }
};

auto& scene = game->descriptiveEvents();
scene.add(std::make_unique<Introduzione>());
scene.start(player, "intro");   // prepare(): mondo fermo
scene.execute(player);          // run() e finish()
if (scene.hasNext())
    scene.startNext(player);
```

L'evento accodato (`primo_regalo`) va aggiunto anche lui con `add`. `frozen()` ti dice se bloccare i comandi, `hasRun` se la scena c'è già stata, `cancel()` annulla tutto.

Esempi: `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Avanti: [12. Il ciclo di gioco](12-game-loop.md)
