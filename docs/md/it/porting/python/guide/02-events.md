# 2. Eventi: le regole del gioco

[Indice](../00-index.md) · [Reference degli eventi](../reference/07-events.md)

Un evento è una piccola classe che dice **cosa succede in un certo momento**: quando vinci, quando compri, quando entri in una mappa. La libreria ne registra 46 già pronti. Li puoi sostituire, estendere o affiancare con i tuoi.

È il modo principale per rendere il gioco tuo senza toccare la libreria.

## Come funziona

```mermaid
flowchart LR
    tu["Il tuo gioco: shops.buy"] --> servizio["Il servizio controlla che si possa"]
    servizio --> evento["Evento shop_bought"]
    evento --> effetto["Soldi e strumenti si muovono"]
```

Il servizio controlla. L'evento agisce. Se cambi l'evento, cambi la regola.

## Il tuo primo evento

Tre passi: scrivi la classe, registrala all'avvio, lascia che parta.

```python
import pokelib


class SconfittaGentile(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(SconfittaGentile())
```

Da ora perdere non costa soldi e non ti sposta.

| Metodo | Quando usarlo |
|---|---|
| `replace` | per un id che esiste già (tutti quelli standard) |
| `add` | per un id nuovo, tuo. Errore se c'è già |
| `run(player, id, soggetto)` | per farlo partire a mano. Errore se l'id non esiste |

Registra i tuoi eventi **subito dopo `create_game_context`**, prima di `new_game` e di caricare una partita.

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

```python
class MusicaDiMappa(pokelib.GameEvent):
    def __init__(self):
        self.base = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.base.run(context)
        print("musica di", context.subject)
```

```python
game.events.replace(MusicaDiMappa())
```

Ogni id ha **un solo evento**. Se vuoi due reazioni, mettile nella stessa classe.

## Dare al tuo evento ciò che gli serve

Il tuo evento è un oggetto tuo: passagli nel suo `__init__` il tuo sistema audio, i menu, quello che vuoi.

```python
class Suoni:
    def suona(self, name):
        print("suono", name)


class FanfaraMedaglia(pokelib.GameEvent):
    def __init__(self, suoni):
        self.suoni = suoni
        self.base = pokelib.StandardEvent("badge_earned")

    def id(self):
        return "badge_earned"

    def run(self, context):
        self.base.run(context)
        self.suoni.suona("medaglia_" + context.subject)
```

```python
suoni = Suoni()
game.events.replace(FanfaraMedaglia(suoni))
```

`suoni` deve vivere quanto `game`.

## Quali momenti esistono

Ogni id è disponibile anche come regola standard: `pokelib.StandardEvent("shop_bought")` la costruisce e il suo `run(context)` fa ciò che fa la libreria. Vale per tutti.

### Quelli che contengono una regola

Se li sostituisci, **quella cosa la devi fare tu**.

| Id | Parte quando | Regola di serie |
|---|---|---|
| `new_game` | `new_game` | dotazione di `newgame.json` |
| `defeat` | `defeat.resolve` | toglie soldi, cura, ti riporta indietro |
| `victory` | batti un allenatore | evoluzioni, flag, medaglia |
| `wild_victory`, `caught`, `fled` | finisce una lotta selvatica | evoluzioni |
| `level_up` | sale un livello | amicizia in più |
| `pokemon_fainted` | uno dei tuoi va KO | amicizia -1 |
| `evolution` | un'evoluzione | Pokédex |
| `step_taken` | un passo | pensione e uova |
| `egg_hatched` | un uovo si schiude | Pokédex, amicizia 120 |
| `shop_bought`, `shop_sold` | `shops.buy`, `sell` | soldi e strumenti si muovono |
| `center_healed` | `center.heal` | cura e ricorda il Centro |
| `pc_deposit`, `pc_withdraw` | `center.deposit`, `withdraw` | sposta il Pokémon |
| `quest_started`, `quest_completed` | `quests` | avvia, premia e chiude |
| `pokemon_received`, `trade_completed` | regali e scambi | Pokédex |
| `starter_chosen` | `gifts.choose_starter` | flag `has_starter` |
| `map_enter` | arrivi su una mappa | mappa visitata, utile al Volo |
| `building_enter`, `building_exit`, `fly_to` | edifici e Volo | gira il giocatore; `fly_to` lo sposta anche a destinazione |
| `game_loaded` | carichi una partita | se la mappa non esiste più, torni all'inizio |
| `item_found` | raccogli uno strumento da terra | lo mette nello zaino o, se è pieno, nel PC |
| `badge_earned` | medaglia nuova | alza l'obbedienza (il livello viene dal capopalestra) |
| `pc_opened` | `center.open_pc` | apre il PC sul box che ha posto |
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

```python
def on_notice(notice, player):
    if notice.id == "badge_earned":
        show_badge(notice.subject)

    if notice.id == "map_enter":
        change_music(notice.subject)


handle = game.events.add_observer(on_notice)
```

`remove_observer(handle)` la toglie. La funzione gira sul thread che ha lanciato l'evento: con `battle_sessions` quelli della lotta partono dal thread della lotta, quindi accoda i messaggi invece di disegnare lì.

## Perché il mio evento non parte?

Gli eventi partono dai **servizi**. Chiamando i modelli o i livelli bassi li salti.

| Se chiami | Non parte | Chiama invece |
|---|---|---|
| `pokemon.evolve_to` | `evolution` | `evolutions.evolve` |
| `pokemon.change_friendship` | `friendship_changed` | `friendship.change` |
| `player.receive_pokemon` | `pokemon_received` | `gifts.give` |
| `player.deposit_to_pc` | `pc_deposit` | `center.deposit` |
| `player.set_flag` | `story_flag_set` | `story.set` |
| `world.move` | `step_taken`, `map_enter` | `exploration.step` |
| `item_service.use_from_bag` | `item_used` | `item_service.use_on_party` |
| `battle_engine.run` contro selvatici | `wild_victory`, `caught`, `fled` | aggiungi `exploration.finish_wild` |
| `save_service.save` | `game_saved` | `save_service.save_game` |

Con `battle_sessions` la lotta gira su un altro thread, e così gli eventi che partono durante la lotta.

## Eventi sulla mappa

Sono eventi con un id tuo, scritto nel file della mappa: un cartello, un incontro di storia, lo starter. Vedi [Persone, posti e storia](11-places-and-people.md#eventi).

## Gli altri due «eventi»

| Nome | Cos'è | Dove |
|---|---|---|
| `BattleEvent` | un messaggio della lotta («ha usato Braciere») da mostrare | [Lotte](06-battles.md#mostrare-gli-eventi) |
| `DescriptiveEvent` | una scena a mondo fermo (introduzione, cerimonia) | [Scene](11-places-and-people.md#scene-che-fermano-il-mondo) |

## Cambiare il resto

Gli eventi coprono le regole. Per tutto il resto:

| Voglio cambiare | Come |
|---|---|
| numeri, specie, mappe, testi | i [dati JSON](09-your-content.md) |
| le scelte in lotta | il tuo `BattleController` |
| l'IA avversaria | `battle_ais.add`, [qui](06-battles.md#lavversario-lia) |
| quando un'azione è permessa | una tua classe che tiene il servizio, controlla prima e poi lo chiama |

I servizi non si possono sostituire dentro la libreria: `create_game_context` li crea da sé.

Avanti: [3. Pokémon](03-pokemon.md)
