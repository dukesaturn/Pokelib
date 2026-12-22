# 6. Modelos

[← Referência](00-index.md)

Os modelos são os objetos que os serviços entregam a você. Não se substituem: quem os cria é a biblioteca. Para acrescentar informações suas, use as flags, `GameState.set_setting` ou um mapa seu mantido à parte.

**Nesta página**

| Item | Para que serve |
|---|---|
| [Pokemon](#pokemon) | Um Pokémon vivo |
| [Trainer, Player, Npc](#trainer-player-npc) | Treinadores e jogador |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Mochila, PC, creche e Pokédex |
| [GameState](#gamestate) | A partida que se salva |
| [Dados de jogo](#dados-de-jogo) | São somente leitura e vêm de `data` |
| [Mundo](#mundo) | Posição, direções e a vista do mapa |
| [Batalha](#batalha) | O lado 0 é você, o lado 1 é o adversário |
| [Erros](#erros) | Índices fora dos limites e quantidades negativas lançam as exceções padrão |

## Pokemon

Um Pokémon vivo. É criado com `pokemon_factory`.

| Grupo | Métodos |
|---|---|
| identidade | `species`, `base_species`, `nature`, `nickname`, `set_nickname`, `gender`, `ability_id`, `shiny`, `owner_id`, `original_trainer_id`, `original_trainer_name`, `original_trainer_number` |
| crescimento | `level`, `max_level`, `experience`, `experience_for_next_level`, `gain_experience` |
| estatísticas | `stats`, `stat`, `ivs`, `evs`, `ev`, `total_evs`, `add_ev` |
| saúde | `hp`, `max_hp`, `is_fainted`, `take_damage`, `heal`, `revive`, `restore_fully` |
| status | `status`, `can_have_status`, `set_status`, `clear_status` |
| golpes | `moves`, `knows_move`, `can_learn_by_machine`, `has_free_move_slot`, `learn_move`, `replace_move`, `can_forget_move`, `use_pp`, `restore_pp`, `raise_max_pp`, `relearnable_moves` |
| golpes em espera | `pending_moves`, `learn_pending_move`, `discard_pending_move` |
| item e amizade | `held_item_id`, `set_held_item`, `friendship`, `change_friendship` |
| ovos | `is_egg`, `egg_steps`, `step_egg` |
| evolução | `level_evolution`, `item_evolution`, `friendship_evolution`, `trade_evolution`, `evolve_to` |
| batalha | `transform_into`, `override_move`, `assume_form`, `revert_transform`, `is_transformed`, `is_battle_form` |
| cópia | `snapshot` |

**O que você pode fazer com ele:** tela de resumo, barra de experiência, “quer aprender um golpe”, relembrador de golpes.

```python
pokemon = player.party_member(0)
pokemon.set_nickname("Fiamma")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

Os métodos do modelo não executam eventos. Para evoluir ou mudar a amizade, use os serviços.

## Trainer, Player, Npc

`Trainer` é a base.

| De todos | Métodos |
|---|---|
| identidade | `id`, `gender` |
| dinheiro e mochila | `money`, `add_money`, `spend_money`, `bag` |
| equipe | `party`, `party_member`, `party_full`, `add_to_party`, `remove_from_party`, `swap_party`, `first_able_index`, `able_count`, `has_able_pokemon`, `heal_all` |

| Só `Player` | Métodos |
|---|---|
| nome, ID de treinador e coleções | `name`, `trainer_number`, `set_trainer_number`, `pokedex`, `pc`, `day_care` |
| receber | `receive_pokemon`, `deposit_to_pc`, `withdraw_from_pc` |
| insígnias e flags | `add_badge`, `has_badge`, `badges`, `flags`, `has_flag`, `set_flag`, `clear_flag` |
| posição | `location`, `facing`, `front`, `last_center` |
| obediência e PC | `obedience_level`, `pc_items` (itens colocados no PC) |
| mundo | `visited_maps`, `has_visited`, `mark_visited`, `repel_steps`, `tile_changes`, `change_tile` |

| Só `Npc` | Métodos |
|---|---|
| dados | `name_key`, `trainer_class`, `reward`, `ai_id`, `active_per_side`, `dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

O `set_flag` do modelo não verifica o nome. O `story.set`, sim.

## Bag, PcStorage, DayCare, Pokedex

| Modelo | Métodos |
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

A partida inteira: é o que se salva. É um contêiner que mantém juntos o jogador, o tempo jogado, a hora do mundo e as suas configurações, assim salvar é uma linha só. É criado com `new_game`. Para a explicação completa, veja [Como a biblioteca pensa](../guide/00-concepts.md#gamestate-a-partida-inteira).

| Método | Faz |
|---|---|
| `player` | o jogador |
| `play_time_seconds`, `add_play_time` | tempo jogado |
| `game_seconds` (assignable) | relógio do jogo |
| `setting`, `set_setting`, `clear_setting`, `settings` | dados seus, texto por texto |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## Dados de jogo

São somente leitura e vêm de `data`.

| Tipo | Contém |
|---|---|
| `SpeciesData` | tipos, estatísticas base, habilidades, golpes por nível (`learnset`), golpes de TM/HM (`machine_moves`), evoluções, formas, encontros, ovos |
| `MoveData` | tipo, categoria, poder, precisão, PP, prioridade, alvo, efeitos |
| `AbilityData` | efeitos |
| `ItemData` | categoria, preço, efeitos, item segurado, vara, repelente |
| `Nature` | estatística que sobe e que desce |
| `GrowthRate` | experiência por nível |
| `TypeChart` | tipos e eficácia |
| `TrainerData` | equipe, mochila, prêmio, IA, diálogos, `obedience_level` (para quem dá insígnias) |
| `ShopData`, `QuestData` | mercadoria; condições, objetivos e prêmios |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | as regras numéricas |

Os efeitos são classes diferentes, uma por tipo. Com `isinstance` você descobre o que um golpe faz:

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
```

## Mundo

| Tipo | Contém |
|---|---|
| `MapData` | casas, prédios, saídas, treinadores, eventos, pessoas, itens |
| `TileData` | gênero (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), golpe exigido, encontros |
| `BuildingData` | porta, interior, loja, serviços, fachada |
| `Location` | mapa, posição, prédio, ponto de retorno |
| `WorldView` | tudo o que é preciso para desenhar a cena |
| `TileChange` | uma casa alterada por Cut ou Rock Smash |

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## Batalha

| Tipo | Contém |
|---|---|
| `Battle` | o estado, somente leitura: `turn`, `trainer(lado)`, `active(lado, posicao)`, `stage`, `weather`, `terrain`, `is_trapped`, `log`, `history` |
| `BattleAction` | `fight`, `switch_to`, `use_item`, `throw_ball`, `run`, com `.from(posicao)` e `.at(lado, posicao)` |
| `BattleSetup` | contra quem e em quais condições |
| `BattleEvent` | chave e parâmetros: `key`, `has`, `number`, `text` |
| `BattleHistory` | golpes usados, entradas, nocautes |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | o que uma sessão entrega |

O lado 0 é você, o lado 1 é o adversário.

## Erros

| Tipo | Quando |
|---|---|
| `DataError` | JSON errado, id desconhecido |
| `SaveError` | salvamento ilegível ou não gravável |
| `WorldError` | ação impossível no mundo |

Índices fora dos limites e quantidades negativas lançam as exceções padrão.
