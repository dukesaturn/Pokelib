# 7. Eventi

[← Reference](00-index.md)

Ci sono tre famiglie, diverse tra loro.

| Famiglia | Cos'è | La scrivi per |
|---|---|---|
| `IGameEvent` | una regola che scatta in un momento | cambiare cosa succede |
| `BattleEvent` | un messaggio dalla lotta | mostrare la lotta |
| `IDescriptiveEvent` | una scena a mondo fermo | raccontare |

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [IGameEvent](#igameevent) | La regola di un'azione (la puoi sostituire) |
| [Eventi di lotta](#eventi-di-lotta) | Li riceve `IBattleObserver` |
| [Scene](#scene) | Vedi [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents) |

## IGameEvent

Ha due metodi: `id()` e `run(context)`. `EventContext` porta `game`, `player`, `subject`, `index` (posizione in squadra, o `kNoPartyIndex`) e `amount` (una quantità).

Dopo ogni esecuzione il giocatore riceve il flag `event:<id>`.

### Eventi standard

Sono **tutti già registrati** quando crei il contesto. Si cambiano con `replace`; `add` serve solo per gli id tuoi.

Sostituire un evento significa sostituire la sua regola. Se riscrivi `shop_bought` e non togli i soldi, l'acquisto non costa nulla e non consegna nulla.

La classe di ogni evento ha il nome dell'id (`shop_bought` è `ShopBoughtEvent`) e la costante `kId`. Si includono tutte con `pokelib/events/StandardEvents.hpp`.

#### Partita e lotta

| Id | Quando | `subject` | Cosa fa di base |
|---|---|---|---|
| `new_game` | `newGame` | | squadra, zaino, soldi, flag e posizione di `newgame.json` |
| `defeat` | `defeat().resolve` | | toglie soldi, cura, sposta |
| `victory` | allenatore battuto | id allenatore | evoluzioni, flag, medaglia |
| `wild_victory`, `caught`, `fled` | fine lotta selvatica | specie | evoluzioni |
| `trainer_challenged` | inizio sfida | id allenatore | niente |
| `level_up` | salita di livello (`index`) | specie | amicizia |
| `level_cap_reached` | livello massimo (`index`) | specie | niente |
| `move_learn_requested` | mossa in attesa in lotta | specie | niente |
| `pokemon_fainted` | un tuo Pokémon è KO (`index`) | specie | amicizia -1 |
| `evolution` | dopo un'evoluzione | nuova specie | segna nel Pokédex |
| `status_applied` | un tuo Pokémon prende uno stato in lotta (`index`) | id dello stato | niente |
| `status_cured` | un tuo Pokémon guarisce da uno stato in lotta (`index`) | id dello stato | niente |
| `badge_earned` | medaglia nuova (`amount` = livello) | id medaglia | **alza l'obbedienza** |

`wild_victory`, `caught` e `fled` partono con `battleSessions().wild` o con `exploration().finishWild`.

#### Mondo

| Id | Quando | `subject` | Cosa fa di base |
|---|---|---|---|
| `step_taken` | ogni passo | id mappa | pensione e uova |
| `map_enter` | cambio mappa | id mappa | segna la mappa visitata |
| `map_exit` | cambio mappa | id mappa | niente |
| `building_enter`, `building_exit` | edificio | id edificio | gira il giocatore su o giù |
| `talk` | dialogo | chiave del testo | niente |
| `item_found` | oggetto raccolto (`amount`) | id strumento | **zaino**, o PC se è pieno |
| `shiny_found` | selvatico shiny | specie | niente |
| `field_move_used` | mossa per muoversi | id mossa | niente |
| `fly_to` | Volo | id mappa | sposta il giocatore a destinazione e lo gira in giù |
| `time_of_day_changed` | cambio fascia | id fascia | niente |

#### Posti, raccolte e storia

| Id | Quando | `subject` | Cosa fa di base |
|---|---|---|---|
| `shop_bought` | `shops().buy` (`amount`) | id strumento | **paga e consegna** |
| `shop_sold` | `shops().sell` (`amount`) | id strumento | **toglie e incassa** |
| `center_healed` | `center().heal` | id mappa | **cura** e ricorda il Centro |
| `pc_opened` | `center().openPc` | id mappa | **apre il box** con posto |
| `pc_deposit` | `center().deposit` (`index`) | specie | **deposita** |
| `pc_withdraw` | `center().withdraw` (`index` box, `amount` casella) | specie | **ritira** |
| `quest_started` | `quests().start` | id quest | **avvia** la quest |
| `quest_completed` | `quests().complete` | id quest | **premi** e chiusura |
| `pokemon_received` | `gifts().give` | specie | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | specie | flag `has_starter` |
| `trade_completed` | scambio, una volta per giocatore | specie ricevuta | Pokédex |
| `egg_hatched` | uovo schiuso (`index`) | specie | Pokédex, amicizia 120 |
| `item_used` | `useOnParty` | id strumento | niente |
| `friendship_changed` | amicizia (`index`) | specie | niente |
| `story_flag_set` | flag nuovo | il flag | niente |
| `game_won` | Lega vinta | `champion` | niente |
| `game_saved` | `saveGame` | id mappa | niente |
| `game_loaded` | caricamento | | se la mappa non esiste, ti riporta all'inizio |
| `heal_party` | da una mappa | | cura la squadra |
| `hall_of_fame` | da una mappa | | medaglia `champion`, 20000, `game_won` |

Gli eventi "niente" esistono per essere riempiti da te (testi, suoni, scene) e si possono [osservare](../guide/02-events.md#osservare-gli-eventi-dal-gioco) senza sostituirli.

### Dichiarazione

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

### Esempio

Sostituire da zero:

```cpp
class SoftDefeat final : public IGameEvent {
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
game.events().replace(std::make_unique<SoftDefeat>());
```

Tenere la regola di base e aggiungerne una:

```cpp
class VictoryWithPrize final : public IGameEvent {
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
game.events().replace(std::make_unique<VictoryWithPrize>());
```

Per aggiungere qualcosa a un evento che fa niente basta sostituirlo:

```cpp
class MapMusic final : public IGameEvent {
public:
    std::string id() const override {
        return MapEnterEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        std::cout << "musica di " << context.subject << "\n";
    }

private:
    MapEnterEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<MapMusic>());
```

C'è **un solo evento per id**. Se ti servono due reazioni, mettile nella stessa classe.

### Eventi di mappa

Sono eventi con un id tuo, scritto nella mappa: scattano al passo o al tasto azione. Il testo è la chiave `event.<id>`. `events().missing()` elenca quelli dimenticati. Vedi la [guida](../guide/11-places-and-people.md#scrivere-un-evento).

### Cosa puoi farci

Obiettivi, musica per mappa, statistiche, salvataggio automatico, regole economiche tue.

## Eventi di lotta

Li riceve `IBattleObserver`. `describeBattleEvent(evento, localization)` li trasforma in frasi.

| Momento | Chiavi |
|---|---|
| inizio e fine | `start_wild`, `start_trainer`, `battle_won`, `battle_lost`, `ran_away`, `cannot_escape`, `money_gained` |
| campo | `send_out`, `switch_out`, `fainted`, `form_changed`, `transformed`, `move_copied` |
| mosse | `move_used`, `missed`, `no_effect`, `no_moves_left`, `charging`, `hit_count`, `one_hit_ko` |
| danno | `damage`, `critical`, `super_effective`, `not_very_effective`, `drained`, `recoil`, `hurt_itself`, `residual_damage` |
| stati | `status_inflicted`, `status_failed`, `status_cured`, `asleep`, `woke_up`, `frozen_solid`, `thawed`, `full_paralysis`, `flinched` |
| stati volatili | `confusion_inflicted`, `confused`, `confusion_ended`, `infatuated`, `in_love`, `immobilized_by_love`, `trapped`, `trap_damage`, `trap_ended` |
| statistiche | `stat_rose`, `stat_rose_sharply`, `stat_fell`, `stat_fell_sharply`, `stat_cant_go_higher`, `stat_cant_go_lower` |
| protezioni | `protect_up`, `protected`, `protect_failed`, `screen_up`, `screen_ended` |
| meteo e campo | `weather_started`, `weather_ended`, `weather_damage`, `terrain_started`, `terrain_ended`, `terrain_heal`, `terrain_blocked` |
| abilità e strumenti | `ability_activated`, `ability_immune`, `ability_blocked`, `held_item_used`, `held_item_heal`, `held_item_survived`, `held_item_recoil`, `held_item_contact` |
| zaino e cattura | `item_used`, `foe_item_used`, `hp_restored`, `revived`, `ball_thrown`, `ball_shakes`, `broke_free`, `caught`, `sent_to_pc` |
| crescita | `exp_gained`, `level_up`, `move_learned`, `wants_to_learn` |

I parametri più comuni sono `side`, `slot`, `index`, `species`, `nickname`, `hp`, `maxHp`, `move` e `amount`. Controlla con `has` prima di leggerli.

**Sostituire:** le frasi si cambiano in `locales/`, alla voce `battle.<chiave>`. Le chiavi sono fisse.

## Scene

Vedi [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents). Si aggiungono ma non si sostituiscono. Non ci sono scene già pronte.
