# 2. Eventi: le regole del gioco

[Indice](../00-index.md) · [Reference degli eventi](../reference/07-events.md)

Un evento è una piccola classe che dice **cosa succede in un certo momento**: quando vinci, quando compri, quando entri in una mappa. La libreria ne registra 46 già pronti. Li puoi sostituire, estendere o affiancare con i tuoi.

È il modo principale per rendere il gioco tuo senza toccare la libreria.

## Come funziona

```mermaid
flowchart LR
    tu["Il tuo gioco: shops().buy"] --> servizio["Il servizio controlla che si possa"]
    servizio --> evento["Evento shop_bought"]
    evento --> effetto["Soldi e strumenti si muovono"]
```

Il servizio controlla. L'evento agisce. Se cambi l'evento, cambi la regola.

## Il tuo primo evento

Tre passi: scrivi la classe, registrala all'avvio, lascia che parta.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class SconfittaGentile final : public pokelib::IGameEvent {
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
game->events().replace(std::make_unique<SconfittaGentile>());
```

Da ora perdere non costa soldi e non ti sposta.

| Metodo | Quando usarlo |
|---|---|
| `replace` | per un id che esiste già (tutti quelli standard) |
| `add` | per un id nuovo, tuo. Errore se c'è già |
| `run(player, id, soggetto)` | per farlo partire a mano. Errore se l'id non esiste |

Registra i tuoi eventi **subito dopo `createGameContext`**, prima di `newGame` e di caricare una partita.

## Cosa ti arriva in `run`

| Campo | Cos'è |
|---|---|
| `c.game` | tutti i servizi |
| `c.player` | il giocatore |
| `c.subject` | di cosa si parla: specie, strumento, mappa, allenatore |
| `c.index` | il posto in squadra, quando serve |
| `c.amount` | una quantità, per esempio quanti ne hai comprati |

## Aggiungere senza perdere la regola di base

`replace` butta via la regola di serie. Per tenerla, chiamala dal tuo evento:

```cpp
class MusicaDiMappa final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::MapEnterEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        std::cout << "musica di " << c.subject << '\n';
    }

private:
    pokelib::MapEnterEvent base_;
};
```

```cpp
game->events().replace(std::make_unique<MusicaDiMappa>());
```

Ogni id ha **un solo evento**. Se vuoi due reazioni, mettile nella stessa classe.

## Dare al tuo evento ciò che gli serve

Il tuo evento è un oggetto tuo: passagli nel costruttore il tuo sistema audio, i menu, quello che vuoi.

```cpp
struct Suoni {
    void suona(const std::string& nome) {
        std::cout << "suono " << nome << '\n';
    }
};

class FanfaraMedaglia final : public pokelib::IGameEvent {
public:
    explicit FanfaraMedaglia(Suoni& suoni) : suoni_(suoni) {}

    std::string id() const override {
        return pokelib::BadgeEarnedEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        suoni_.suona("medaglia_" + c.subject);
    }

private:
    Suoni& suoni_;
    pokelib::BadgeEarnedEvent base_;
};
```

```cpp
Suoni suoni;
game->events().replace(std::make_unique<FanfaraMedaglia>(suoni));
```

`suoni` deve vivere quanto `game`.

## Quali momenti esistono

L'id `shop_bought` corrisponde alla classe `pokelib::ShopBoughtEvent`, con la costante `kId`. Vale per tutti.

### Quelli che contengono una regola

Se li sostituisci, **quella cosa la devi fare tu**.

| Id | Parte quando | Regola di serie |
|---|---|---|
| `new_game` | `newGame` | dotazione di `newgame.json` |
| `defeat` | `defeat().resolve` | toglie soldi, cura, ti riporta indietro |
| `victory` | batti un allenatore | evoluzioni, flag, medaglia |
| `wild_victory`, `caught`, `fled` | finisce una lotta selvatica | evoluzioni |
| `level_up` | sale un livello | amicizia in più |
| `pokemon_fainted` | uno dei tuoi va KO | amicizia -1 |
| `evolution` | un'evoluzione | Pokédex |
| `step_taken` | un passo | pensione e uova |
| `egg_hatched` | un uovo si schiude | Pokédex, amicizia 120 |
| `shop_bought`, `shop_sold` | `shops().buy`, `sell` | soldi e strumenti si muovono |
| `center_healed` | `center().heal` | cura e ricorda il Centro |
| `pc_deposit`, `pc_withdraw` | `center().deposit`, `withdraw` | sposta il Pokémon |
| `quest_started`, `quest_completed` | `quests()` | avvia, premia e chiude |
| `pokemon_received`, `trade_completed` | regali e scambi | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | flag `has_starter` |
| `map_enter` | arrivi su una mappa | mappa visitata, utile al Volo |
| `building_enter`, `building_exit`, `fly_to` | edifici e Volo | gira il giocatore; `fly_to` lo sposta anche a destinazione |
| `game_loaded` | carichi una partita | se la mappa non esiste più, torni all'inizio |
| `item_found` | raccogli uno strumento da terra | lo mette nello zaino o, se è pieno, nel PC |
| `badge_earned` | medaglia nuova | alza l'obbedienza (il livello viene dal capopalestra) |
| `pc_opened` | `center().openPc` | apre il PC sul box che ha posto |
| `heal_party`, `hall_of_fame` | li metti su una mappa | cura; premi della Lega |

### Quelli pronti da riempire

Di serie non fanno niente. Sono i posti per testi, suoni, scene e obiettivi, e si possono [osservare](#osservare-gli-eventi-dal-gioco).

| Id | Parte quando |
|---|---|
| `map_exit` | lasci una mappa |
| `talk` | parli con qualcuno |
| `status_applied`, `status_cured` | un tuo Pokémon prende o perde uno stato in lotta (`subject` è l'id dello stato) |
| `shiny_found` | compare un cromatico |
| `trainer_challenged` | inizia una sfida |
| `game_won` | Lega vinta |
| `level_cap_reached`, `move_learn_requested` | livello massimo, mossa in attesa |
| `friendship_changed`, `item_used` | amicizia, strumento usato |
| `field_move_used` | Surf e simili |
| `time_of_day_changed` | cambia la fascia oraria |
| `story_flag_set`, `game_saved` | flag nuovo, salvataggio |

## Osservare gli eventi dal gioco

Anche gli eventi vuoti si possono osservare: il gioco si iscrive e riceve una notifica **dopo** ogni evento, qualunque sia, con id, `subject`, `index` e `amount`.

```cpp
const int handle = game->events().addObserver(
    [](const pokelib::EventNotice& notice, const pokelib::Player& player) {
        if (notice.id == "badge_earned")
            mostraMedaglia(notice.subject);
        if (notice.id == "map_enter")
            cambiaMusica(notice.subject);
    });
```

`removeObserver(handle)` la toglie. La funzione gira sul thread che ha lanciato l'evento: con `battleSessions()` quelli della lotta partono dal thread della lotta, quindi accoda i messaggi invece di disegnare lì.

## Perché il mio evento non parte?

Gli eventi partono dai **servizi**. Chiamando i modelli o i livelli bassi li salti.

| Se chiami | Non parte | Chiama invece |
|---|---|---|
| `pokemon.evolveTo` | `evolution` | `evolutions().evolve` |
| `pokemon.changeFriendship` | `friendship_changed` | `friendship().change` |
| `player.receivePokemon` | `pokemon_received` | `gifts().give` |
| `player.depositToPc` | `pc_deposit` | `center().deposit` |
| `player.setFlag` | `story_flag_set` | `story().set` |
| `world().move` | `step_taken`, `map_enter` | `exploration().step` |
| `itemService().useFromBag` | `item_used` | `itemService().useOnParty` |
| `battleEngine().run` contro selvatici | `wild_victory`, `caught`, `fled` | aggiungi `exploration().finishWild` |
| `saveService().save` | `game_saved` | `saveService().saveGame` |

Con `battleSessions()` la lotta gira su un altro thread, e così gli eventi che partono durante la lotta.

## Eventi sulla mappa

Sono eventi con un id tuo, scritto nel file della mappa: un cartello, un incontro di storia, lo starter. Vedi [Persone, posti e storia](11-places-and-people.md#eventi).

## Gli altri due «eventi»

| Nome | Cos'è | Dove |
|---|---|---|
| `BattleEvent` | un messaggio della lotta («ha usato Braciere») da mostrare | [Lotte](06-battles.md#mostrare-gli-eventi) |
| `IDescriptiveEvent` | una scena a mondo fermo (introduzione, cerimonia) | [Scene](11-places-and-people.md#scene-che-fermano-il-mondo) |

## Cambiare il resto

Gli eventi coprono le regole. Per tutto il resto:

| Voglio cambiare | Come |
|---|---|
| numeri, specie, mappe, testi | i [dati JSON](09-your-content.md) |
| le scelte in lotta | il tuo `IBattleController` |
| l'IA avversaria | `battleAis().add`, [qui](06-battles.md#lavversario-lia) |
| quando un'azione è permessa | una tua classe [che avvolge il servizio](../reference/00-index.md#linvolucro) |

I servizi non si possono sostituire dentro la libreria: `createGameContext` li crea da sé.

Avanti: [3. Pokémon](03-pokemon.md)
