# 6. Modelli

[← Reference](00-index.md)

I modelli sono gli oggetti che i servizi ti danno. Non si sostituiscono: li crea la libreria. Per aggiungere informazioni tue usa i flag, `GameState.set_setting` oppure una tua mappa che tieni a parte.

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [Pokemon](#pokemon) | Un Pokémon vivo |
| [Trainer, Player, Npc](#trainer-player-npc) | Allenatori e giocatore |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Zaino, PC, pensione e Pokédex |
| [GameState](#gamestate) | La partita che si salva |
| [Dati di gioco](#dati-di-gioco) | Sono in sola lettura e arrivano da `data` |
| [Mondo](#mondo) | Posizione, direzioni e la vista della mappa |
| [Lotta](#lotta) | Il lato 0 sei tu, il lato 1 è l'avversario |
| [Errori](#errori) | Indici fuori dai limiti e quantità negative lanciano le eccezioni standard |

## Pokemon

Un Pokémon vivo. Si crea con `pokemon_factory`.

| Gruppo | Metodi |
|---|---|
| identità | `species`, `base_species`, `nature`, `nickname`, `set_nickname`, `gender`, `ability_id`, `shiny`, `owner_id`, `original_trainer_id`, `original_trainer_name`, `original_trainer_number` |
| crescita | `level`, `max_level`, `experience`, `experience_for_next_level`, `gain_experience` |
| statistiche | `stats`, `stat`, `ivs`, `evs`, `ev`, `total_evs`, `add_ev` |
| salute | `hp`, `max_hp`, `is_fainted`, `take_damage`, `heal`, `revive`, `restore_fully` |
| stato | `status`, `can_have_status`, `set_status`, `clear_status` |
| mosse | `moves`, `knows_move`, `can_learn_by_machine`, `has_free_move_slot`, `learn_move`, `replace_move`, `can_forget_move`, `use_pp`, `restore_pp`, `raise_max_pp`, `relearnable_moves` |
| mosse in attesa | `pending_moves`, `learn_pending_move`, `discard_pending_move` |
| strumento e amicizia | `held_item_id`, `set_held_item`, `friendship`, `change_friendship` |
| uova | `is_egg`, `egg_steps`, `step_egg` |
| evoluzione | `level_evolution`, `item_evolution`, `friendship_evolution`, `trade_evolution`, `evolve_to` |
| lotta | `transform_into`, `override_move`, `assume_form`, `revert_transform`, `is_transformed`, `is_battle_form` |
| copia | `snapshot` |

**Cosa puoi farci:** schermata riepilogo, barra esperienza, "vuole imparare una mossa", ricordamosse.

```python
pokemon = player.party_member(0)
pokemon.set_nickname("Fiamma")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

I metodi del modello non eseguono eventi. Per evolvere o cambiare amicizia usa i servizi.

## Trainer, Player, Npc

`Trainer` è la base.

| Di tutti | Metodi |
|---|---|
| identità | `id`, `gender` |
| soldi e zaino | `money`, `add_money`, `spend_money`, `bag` |
| squadra | `party`, `party_member`, `party_full`, `add_to_party`, `remove_from_party`, `swap_party`, `first_able_index`, `able_count`, `has_able_pokemon`, `heal_all` |

| Solo `Player` | Metodi |
|---|---|
| nome, ID allenatore e raccolte | `name`, `trainer_number`, `set_trainer_number`, `pokedex`, `pc`, `day_care` |
| ricevere | `receive_pokemon`, `deposit_to_pc`, `withdraw_from_pc` |
| medaglie e flag | `add_badge`, `has_badge`, `badges`, `flags`, `has_flag`, `set_flag`, `clear_flag` |
| posizione | `location`, `facing`, `front`, `last_center` |
| obbedienza e PC | `obedience_level`, `pc_items` (strumenti messi nel PC) |
| mondo | `visited_maps`, `has_visited`, `mark_visited`, `repel_steps`, `tile_changes`, `change_tile` |

| Solo `Npc` | Metodi |
|---|---|
| dati | `name_key`, `trainer_class`, `reward`, `ai_id`, `active_per_side`, `dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

`set_flag` del modello non controlla il nome. `story.set` sì.

## Bag, PcStorage, DayCare, Pokedex

| Modello | Metodi |
|---|---|
| `Bag` | `add`, `can_add`, `remove`, `count`, `has`, `empty`, `pocket(categoria)`, `entries` |
| `PcStorage` | `box_count`, `box_size`, `count`, `count_in_box`, `is_full`, `at`, `deposit`, `deposit_at`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `has_egg`, `egg`, `steps` |
| `Pokedex` | `status`, `mark_seen`, `mark_caught`, `seen_count`, `caught_count`, `total_species`, `entries` |

```python
for entry in player.bag.pocket(pokelib.ItemCategory.BALL):
    print(f"{entry.item_id} x{entry.quantity}")
print(f"{player.pokedex.caught_count}/{player.pokedex.total_species}")
```

## GameState

La partita intera: è ciò che si salva. È un contenitore che tiene insieme il giocatore, il tempo giocato, l'ora del mondo e le tue impostazioni, così salvare è una riga sola. Si crea con `new_game`. Per la spiegazione completa vedi [Come ragiona la libreria](../guide/00-concepts.md#gamestate-la-partita-intera).

| Metodo | Fa |
|---|---|
| `player` | il giocatore |
| `play_time_seconds`, `add_play_time` | tempo giocato |
| `game_seconds` (assignable) | orologio di gioco |
| `setting`, `set_setting`, `clear_setting`, `settings` | dati tuoi, testo per testo |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## Dati di gioco

Sono in sola lettura e arrivano da `data`.

| Tipo | Contiene |
|---|---|
| `SpeciesData` | tipi, statistiche base, abilità, mosse per livello (`learnset`), mosse da MT/MN (`machine_moves`), evoluzioni, forme, incontri, uova |
| `MoveData` | tipo, categoria, potenza, precisione, PP, priorità, bersaglio, effetti |
| `AbilityData` | effetti |
| `ItemData` | categoria, prezzo, effetti, strumento tenuto, canna, repellente |
| `Nature` | statistica che sale e che scende |
| `GrowthRate` | esperienza per livello |
| `TypeChart` | tipi ed efficacia |
| `TrainerData` | squadra, zaino, premio, IA, dialoghi, `obedience_level` (per chi dà medaglie) |
| `ShopData`, `QuestData` | merce; condizioni, obiettivi e premi |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | le regole numeriche |

Gli effetti sono classi diverse, una per tipo. Con `isinstance` scopri cosa fa una mossa:

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
```

## Mondo

| Tipo | Contiene |
|---|---|
| `MapData` | caselle, edifici, uscite, allenatori, eventi, persone, oggetti |
| `TileData` | genere (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), mossa richiesta, incontri |
| `BuildingData` | porta, interno, negozio, servizi, facciata |
| `Location` | mappa, posizione, edificio, punto di ritorno |
| `WorldView` | tutto ciò che serve per disegnare la scena |
| `TileChange` | una casella cambiata da Taglio o Spaccaroccia |

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## Lotta

| Tipo | Contiene |
|---|---|
| `Battle` | lo stato, in sola lettura: `turn`, `trainer(lato)`, `active(lato, posto)`, `stage`, `weather`, `terrain`, `is_trapped`, `log`, `history` |
| `BattleAction` | `fight`, `switch_to`, `use_item`, `throw_ball`, `run`, con `.from(posto)` e `.at(lato, posto)` |
| `BattleSetup` | contro chi e con quali condizioni |
| `BattleEvent` | chiave e parametri: `key`, `has`, `number`, `text` |
| `BattleHistory` | mosse usate, ingressi, KO |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | ciò che dà una sessione |

Il lato 0 sei tu, il lato 1 è l'avversario.

## Errori

| Tipo | Quando |
|---|---|
| `DataError` | JSON sbagliato, id sconosciuto |
| `SaveError` | salvataggio illeggibile o non scrivibile |
| `WorldError` | azione non possibile nel mondo |

Indici fuori dai limiti e quantità negative lanciano le eccezioni standard.
